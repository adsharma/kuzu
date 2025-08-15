#include "processor/operator/ddl/vacuum.h"

#include "catalog/catalog.h"
#include "catalog/catalog_entry/node_table_catalog_entry.h"
#include "catalog/catalog_entry/rel_group_catalog_entry.h"
#include "catalog/catalog_entry/table_catalog_entry.h"
#include "common/exception/binder.h"
#include "common/string_format.h"
#include "processor/execution_context.h"
#include "storage/storage_manager.h"

using namespace kuzu::catalog;
using namespace kuzu::common;
using namespace kuzu::storage;

namespace kuzu {
namespace processor {

void Vacuum::executeInternal(ExecutionContext* context) {
    auto clientContext = context->clientContext;
    auto catalog = clientContext->getCatalog();
    auto database = clientContext->getDatabase();
    auto storageManager = database->getStorageManager();

    // Look up the table in the catalog
    auto catalogEntry = catalog->getTableCatalogEntry(clientContext->getTx(), tableName);

    // Check if the table is a node table or relationship table
    switch (catalogEntry->getTableType()) {
    case CatalogEntryType::NODE_TABLE_ENTRY: {
        // Vacuum node table
        auto nodeTable = storageManager->getNodesStore().getNodeTable(catalogEntry->getTableID());
        nodeTable->vacuum(clientContext->getTx());
        break;
    }
    case CatalogEntryType::REL_GROUP_ENTRY: {
        // Vacuum relationship table
        auto relTable = storageManager->getRelsStore().getRelTable(catalogEntry->getTableID());
        relTable->vacuum(clientContext->getTx());
        break;
    }
    default:
        throw BinderException{
            stringFormat("Table {} is not a valid table type for VACUUM operation.", tableName)};
    }

    // Set success message
    auto messageValue = std::make_shared<ValueVector>(LogicalType::STRING(),
        clientContext->getMemoryManager());
    messageValue->setValue(0,
        Value::createValue(stringFormat("Table {} vacuumed successfully.", tableName)));
    messageTable->append(std::vector<common::ValueVector*>{messageValue.get()});
}

} // namespace processor
} // namespace kuzu
