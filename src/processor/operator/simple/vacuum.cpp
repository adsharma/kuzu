#include "processor/operator/ddl/vacuum.h"

#include "catalog/catalog.h"
#include "catalog/catalog_entry/node_table_catalog_entry.h"
#include "catalog/catalog_entry/rel_group_catalog_entry.h"
#include "catalog/catalog_entry/table_catalog_entry.h"
#include "common/exception/binder.h"
#include "common/string_format.h"
#include "processor/execution_context.h"
#include "storage/storage_manager.h"
#include "storage/table/node_table.h"
#include "storage/table/rel_table.h"

using namespace kuzu::catalog;
using namespace kuzu::common;
using namespace kuzu::storage;

namespace kuzu {
namespace processor {

void Vacuum::executeInternal(ExecutionContext* context) {
    auto clientContext = context->clientContext;
    auto catalog = clientContext->getCatalog();
    auto storageManager = clientContext->getStorageManager();

    // Look up the table in the catalog
    auto catalogEntry = catalog->getTableCatalogEntry(clientContext->getTransaction(), tableName);

    // Check if the table is a node table or relationship table
    switch (catalogEntry->getTableType()) {
    case TableType::NODE: {
        // Vacuum node table
        auto table = storageManager->getTable(catalogEntry->getTableID());
        auto nodeTable = table->ptrCast<NodeTable>();
        nodeTable->vacuum(clientContext->getTransaction());
        break;
    }
    case TableType::REL: {
        // Vacuum relationship table
        auto table = storageManager->getTable(catalogEntry->getTableID());
        auto relTable = table->ptrCast<RelTable>();
        relTable->vacuum(clientContext->getTransaction());
        break;
    }
    default:
        throw BinderException{
            stringFormat("Table {} is not a valid table type for VACUUM operation.", tableName)};
    }

    // Set success message
    auto messageValue = std::make_shared<ValueVector>(LogicalType::STRING(),
        clientContext->getMemoryManager());
    messageValue->setNull(0, false);
    messageValue->copyFromValue(0,
        Value::createValue(stringFormat("Table {} vacuumed successfully.", tableName)));
    messageTable->append(std::vector<common::ValueVector*>{messageValue.get()});
}

} // namespace processor
} // namespace kuzu

