#pragma once

#include "parser/statement.h"

namespace kuzu {
namespace parser {

class VacuumStatement : public Statement {
public:
    explicit VacuumStatement(std::string tableName)
        : Statement{common::StatementType::VACUUM}, tableName{std::move(tableName)} {}

    const std::string& getTableName() const { return tableName; }

private:
    std::string tableName;
};

} // namespace parser
} // namespace kuzu
