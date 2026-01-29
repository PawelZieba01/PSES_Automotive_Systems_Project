#include "phm/global_supervision.hpp"

namespace phm {


/**
 * @details Initializes the GlobalSupervision object and creates supervision engines based on the provided configuration.
 */
GlobalSupervision::GlobalSupervision(EntitySupervisionConfig cfg) : cfg_(std::move(cfg)) {
  if (cfg_.logical) logical_ = std::make_unique<LogicalSupervision>(*cfg_.logical);
  if (cfg_.alive) alive_ = std::make_unique<AliveSupervision>(*cfg_.alive);
  if (cfg_.deadline) deadline_ = std::make_unique<DeadlineSupervision>(*cfg_.deadline);
}


/**
 * @details Resets all enabled supervision engines (logical, alive, deadline).
 */
void GlobalSupervision::Reset() {
  if (logical_) logical_->Reset();
  if (alive_) alive_->Reset();
  if (deadline_) deadline_->Reset();
}


/**
 * @details Forwards the checkpoint report to all enabled supervision engines.
 */
void GlobalSupervision::ReportCheckpoint(const EntityId& entity_id,
                                         const CheckpointId& checkpoint_id,
                                         Timestamp ts) {
  if (logical_) logical_->ReportCheckpoint(entity_id, checkpoint_id, ts);
  if (alive_) alive_->ReportCheckpoint(entity_id, checkpoint_id, ts);
  if (deadline_) deadline_->ReportCheckpoint(entity_id, checkpoint_id, ts);
}


/**
 * @details Forwards the tick to the alive supervision engine only (others do not require ticking).
 */
void GlobalSupervision::Tick(const EntityId& entity_id, Timestamp now) {
  if (alive_) alive_->Tick(entity_id, now);
}


/**
 * @details Aggregates the status from all enabled supervision engines. If any engine reports failure, returns failed; otherwise, returns OK.
 */
SupervisionStatus GlobalSupervision::GetLatestSupervisionStatus(const EntityId& /*entity_id*/) const {
  // aggregate inside engine: any FAIL -> FAIL
  if (logical_ && logical_->Status() == SupervisionStatus::kFailed) return SupervisionStatus::kFailed;
  if (alive_ && alive_->Status() == SupervisionStatus::kFailed) return SupervisionStatus::kFailed;
  if (deadline_ && deadline_->Status() == SupervisionStatus::kFailed) return SupervisionStatus::kFailed;
  return SupervisionStatus::kOk;
}


/**
 * @details Collects and concatenates all violations from enabled supervision engines.
 */
std::vector<Violation> GlobalSupervision::GetViolations(const EntityId& /*entity_id*/) const {
  std::vector<Violation> out;
  if (logical_) out.insert(out.end(), logical_->Violations().begin(), logical_->Violations().end());
  if (alive_) out.insert(out.end(), alive_->Violations().begin(), alive_->Violations().end());
  if (deadline_) out.insert(out.end(), deadline_->Violations().begin(), deadline_->Violations().end());
  return out;
}

}  // namespace phm
