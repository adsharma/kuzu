#pragma once

#include "planner/operator/simple/logical_simple.h"

namespace kuzu {
namespace planner {

struct LogicalVacuumPrintInfo : OPPrintInfo {
    std::string tableName;

    explicit LogicalVacuumPrintInfo(std::string tableName) : tableName{std::move(tableName)} {}

    std::string toString() const override { return tableName; }
};

class LogicalVacuum : public LogicalSimple {
    static constexpr LogicalOperatorType type_ = LogicalOperatorType::VACUUM;

public:
    explicit LogicalVacuum(std::string tableName)
        : LogicalSimple{type_}, tableName{std::move(tableName)} {}

    std::string getExpressionsForPrinting() const override { return tableName; }

    const std::string& getTableName() const { return tableName; }

    std::unique_ptr<OPPrintInfo> getPrintInfo() const override {
        return std::make_unique<LogicalVacuumPrintInfo>(tableName);
    }

    std::unique_ptr<LogicalOperator> copy() override {
        return std::make_unique<LogicalVacuum>(tableName);
    }

private:
    std::string tableName;
};

} // namespace planner
} // namespace kuzu
