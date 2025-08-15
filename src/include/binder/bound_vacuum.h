#pragma once

#include "binder/bound_statement.h"

namespace kuzu {
namespace binder {

class BoundVacuumStatement : public BoundStatement {
public:
    explicit BoundVacuumStatement(std::string tableName)
        : BoundStatement{common::StatementType::VACUUM,
              BoundStatementResult::createSingleStringColumnResult()},
          tableName{std::move(tableName)} {}

    const std::string& getTableName() const { return tableName; }

private:
    std::string tableName;
};

} // namespace binder
} // namespace kuzu
