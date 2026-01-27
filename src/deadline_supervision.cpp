#include "phm/deadline_supervision.hpp"

namespace phm {

DeadlineSupervision::DeadlineSupervision(DeadlineConfig cfg) : cfg_(std::move(cfg)) {}

void DeadlineSupervision::Reset() {
  start_ts_.reset();
  status_ = SupervisionStatus::kOk;
  violations_.clear();
}

void DeadlineSupervision::ReportCheckpoint(const EntityId& entity_id,
                                           const CheckpointId& checkpoint_id,
                                           Timestamp ts) {
  if (status_ == SupervisionStatus::kFailed) return;

  if (checkpoint_id == cfg_.start_checkpoint) {
    start_ts_ = ts;
    return;
  }

  if (checkpoint_id == cfg_.end_checkpoint) {
    if (!start_ts_) {
      status_ = SupervisionStatus::kFailed;
      violations_.push_back(Violation{
          ViolationType::kDeadline,
          "Deadline violation on entity '" + entity_id + "': end without start",
          ts});
      return;
    }

    const auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(ts - *start_ts_);
    start_ts_.reset();

    if (dur > cfg_.max_duration) {
      status_ = SupervisionStatus::kFailed;
      violations_.push_back(Violation{
          ViolationType::kDeadline,
          "Deadline violation on entity '" + entity_id + "': duration " + std::to_string(dur.count()) +
              "ms exceeded " + std::to_string(cfg_.max_duration.count()) + "ms",
          ts});
    }
  }
}

SupervisionStatus DeadlineSupervision::Status() const { return status_; }
const std::vector<Violation>& DeadlineSupervision::Violations() const { return violations_; }

}  // namespace phm
