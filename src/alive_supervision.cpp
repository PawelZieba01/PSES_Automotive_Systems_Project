#include "phm/alive_supervision.hpp"

namespace phm {

AliveSupervision::AliveSupervision(AliveConfig cfg) : cfg_(std::move(cfg)) {}

void AliveSupervision::Reset() {
  last_heartbeat_.reset();
  status_ = SupervisionStatus::kOk;
  violations_.clear();
}

void AliveSupervision::ReportCheckpoint(const EntityId& /*entity_id*/,
                                        const CheckpointId& checkpoint_id,
                                        Timestamp ts) {
  if (status_ == SupervisionStatus::kFailed) return;
  if (checkpoint_id == cfg_.heartbeat_checkpoint) {
    last_heartbeat_ = ts;
  }
}

void AliveSupervision::Tick(const EntityId& entity_id, Timestamp now) {
  if (status_ == SupervisionStatus::kFailed) return;
  if (!last_heartbeat_) return; // not started yet -> no fail policy here (hook)

  const auto silence = std::chrono::duration_cast<std::chrono::milliseconds>(now - *last_heartbeat_);
  if (silence > cfg_.max_silence) {
    status_ = SupervisionStatus::kFailed;
    violations_.push_back(Violation{
        ViolationType::kAlive,
        "Alive violation on entity '" + entity_id + "': silence " + std::to_string(silence.count()) +
            "ms exceeded " + std::to_string(cfg_.max_silence.count()) + "ms",
        now});
  }
}

SupervisionStatus AliveSupervision::Status() const { return status_; }
const std::vector<Violation>& AliveSupervision::Violations() const { return violations_; }

}  // namespace phm
