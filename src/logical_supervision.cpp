#include "phm/logical_supervision.hpp"

namespace phm {

LogicalSupervision::LogicalSupervision(LogicalConfig cfg) : cfg_(std::move(cfg)) {}

void LogicalSupervision::Reset() {
  expected_index_ = 0;
  status_ = SupervisionStatus::kOk;
  violations_.clear();
}

void LogicalSupervision::ReportCheckpoint(const EntityId& entity_id,
                                          const CheckpointId& checkpoint_id,
                                          Timestamp ts) {
  if (status_ == SupervisionStatus::kFailed) return;
  if (cfg_.sequence.empty()) return;

  const auto& expected = cfg_.sequence[expected_index_];
  if (checkpoint_id != expected) {
    status_ = SupervisionStatus::kFailed;
    violations_.push_back(Violation{
        ViolationType::kLogical,
        "Logical violation on entity '" + entity_id + "': expected '" + expected +
            "', got '" + checkpoint_id + "'",
        ts});
    return;
  }

  expected_index_++;
  if (expected_index_ >= cfg_.sequence.size()) {
    expected_index_ = 0; // loop the sequence
  }
}

SupervisionStatus LogicalSupervision::Status() const { return status_; }
const std::vector<Violation>& LogicalSupervision::Violations() const { return violations_; }

}  // namespace phm
