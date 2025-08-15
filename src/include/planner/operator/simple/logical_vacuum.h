#pragma once

#include "logical_simple.h"

namespace kuzu {
namespace planner {

class LogicalVacuum : public LogicalSimple {
    static constexpr LogicalOperatorType type_ = LogicalOperatorType::VACUUM;
public:
    explicit LogicalVacuum(std::string tableName)
        : LogicalSimple{LogicalOperatorType::VACUUM}, tableName{std::move(tableName)} {}

    const std::string& getTableName() const { return tableName; }

    std::string getExpressionsForPrinting() const override { return tableName; }

    std::unique_ptr<LogicalOperator> copy() override {
        return std::make_unique<LogicalVacuum>(tableName);
    }

private:
    std::string tableName;
};

} // namespace planner
} // namespace kuzu
