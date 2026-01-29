#include "phm/supervised_entity.hpp"

namespace phm {

/**
 * @details Initializes the SupervisedEntity with the given id and supervision configuration. Sets initial report state to stopped.
 */
SupervisedEntity::SupervisedEntity(EntityId id, EntitySupervisionConfig cfg)
    : id_(std::move(id)), engine_(std::move(cfg)) {
  last_report_.entity_id = id_;
  last_report_.state = EntityHealthState::kStopped;
}

void SupervisedEntity::StartSupervision() {
  supervision_active_ = true;
  engine_.Reset();
  last_report_.violations.clear();
  last_report_.state = EntityHealthState::kOk;
}

/**
 * @details Activates supervision, resets the engine, clears violations, and sets state to OK.
 */
void SupervisedEntity::StopSupervision() {
  supervision_active_ = false;
  last_report_.state = EntityHealthState::kStopped;
}

/**
 * @details Deactivates supervision and sets state to stopped.
 */
void SupervisedEntity::RegisterCheckpoint(const CheckpointId& checkpoint_id, CheckpointType type) {
  checkpoints_.emplace(checkpoint_id, SupervisedCheckpoint(checkpoint_id, type, this));
}

void SupervisedEntity::ReportCheckpoint(const CheckpointId& checkpoint_id, Timestamp ts) {
  if (!supervision_active_) return;
  engine_.ReportCheckpoint(id_, checkpoint_id, ts);

  const auto st = engine_.GetLatestSupervisionStatus(id_);
  const auto v = engine_.GetViolations(id_);
  last_report_.state = MapEngineToEntityState(st, v);
  last_report_.violations = v;
}

/**
 * @details Forwards the checkpoint report to the engine if supervision is active, then updates the last report state and violations.
 */
void SupervisedEntity::Tick(Timestamp ts) {
  if (!supervision_active_) return;
  engine_.Tick(id_, ts);

  const auto st = engine_.GetLatestSupervisionStatus(id_);
  const auto v = engine_.GetViolations(id_);
  last_report_.state = MapEngineToEntityState(st, v);
  last_report_.violations = v;
}

HealthReport SupervisedEntity::GetHealthReport() const {
  return last_report_;
}

/**
 * @details Returns the cached latest health report for this entity.
 */
EntityHealthState SupervisedEntity::GetEntityState() const {
  return last_report_.state;
}

/**
 * @details Returns the current health state from the cached report.
 */
SupervisedCheckpoint* SupervisedEntity::GetCheckpoint(const CheckpointId& id) {
  auto it = checkpoints_.find(id);
  if (it == checkpoints_.end()) return nullptr;
  return &it->second;
}

EntityHealthState SupervisedEntity::MapEngineToEntityState(SupervisionStatus st,
                                                          const std::vector<Violation>& /*violations*/) const {
  if (!supervision_active_) return EntityHealthState::kStopped;
  if (st == SupervisionStatus::kFailed) return EntityHealthState::kFailed;

  // Hook: map warnings/trends to DEGRADED.
  return EntityHealthState::kOk;
}

/**
 * @details Maps the engine's supervision status and violations to an entity health state. Returns stopped if not active, failed if engine failed, otherwise OK. (Hook for mapping warnings/trends to degraded.)
 */
}  // namespace phm
