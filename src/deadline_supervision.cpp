#include "phm/deadline_supervision.hpp"

namespace phm {


/**
 * @details Initializes the DeadlineSupervision object with the provided configuration.
 */
DeadlineSupervision::DeadlineSupervision(DeadlineConfig cfg) : cfg_(std::move(cfg)) {}


/**
 * @details Resets the start timestamp, status, and clears all violations.
 */
void DeadlineSupervision::Reset() {
  start_ts_.reset();
  status_ = SupervisionStatus::kOk;
  violations_.clear();
}


/**
 * @details Handles both start and end checkpoints. On start, records the timestamp. On end, checks if a start was received, then measures the duration and compares to the allowed maximum. If the duration is exceeded or end is received without start, sets status to failed and records a violation. No action is taken if already failed.
 */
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
