#pragma once

#include "processor/operator/sink.h"

namespace kuzu {
namespace processor {

struct VacuumPrintInfo final : OPPrintInfo {
    std::string tableName;

    explicit VacuumPrintInfo(std::string tableName) : tableName{std::move(tableName)} {}

    std::string toString() const override { return tableName; }

    std::unique_ptr<OPPrintInfo> copy() const override {
        return std::unique_ptr<VacuumPrintInfo>(new VacuumPrintInfo(*this));
    }

private:
    VacuumPrintInfo(const VacuumPrintInfo& other) : OPPrintInfo{other}, tableName{other.tableName} {}
};

class Vacuum final : public SimpleSink {
    static constexpr PhysicalOperatorType type_ = PhysicalOperatorType::VACUUM;

public:
    Vacuum(std::string tableName, std::shared_ptr<FactorizedTable> messageTable,
        physical_op_id id, std::unique_ptr<OPPrintInfo> printInfo)
        : SimpleSink{type_, std::move(messageTable), id, std::move(printInfo)},
          tableName{std::move(tableName)} {}

    void executeInternal(ExecutionContext* context) override;

    std::unique_ptr<PhysicalOperator> copy() override {
        return make_unique<Vacuum>(tableName, messageTable, id, printInfo->copy());
    }

private:
    std::string tableName;
};

} // namespace processor
} // namespace kuzu
