#include "phm/health_state_manager.hpp"

namespace phm {


/**
 * @details Initializes the HealthStateManager with a reference to the platform health interface.
 */
HealthStateManager::HealthStateManager(PlatformHealthInterface& phi) : phi_(phi) {}


/**
 * @details Registers a supervised entity by its ID. Ignores null pointers.
 */
void HealthStateManager::RegisterEntity(std::shared_ptr<ISupervisedEntity> entity) {
  if (!entity) return;
  entities_[entity->Id()] = std::move(entity);
}


/**
 * @details Starts supervision for all registered entities, sets system state to running, and notifies the platform interface.
 */
void HealthStateManager::StartAll() {
  for (auto& [_, e] : entities_) {
    e->StartSupervision();
  }
  system_state_ = SystemHealthState::kRunning;
  phi_.SetState(system_state_);
}


/**
 * @details Stops supervision for all registered entities, sets system state to stopped, and notifies the platform interface.
 */
void HealthStateManager::StopAll() {
  for (auto& [_, e] : entities_) {
    e->StopSupervision();
  }
  system_state_ = SystemHealthState::kStopped;
  phi_.SetState(system_state_);
}


/**
 * @details Performs a periodic cycle: ticks all entities, collects their health reports, updates the system state, and reports both entity and system health to the platform interface.
 */
void HealthStateManager::TickAndCollect(Timestamp ts) {
  std::vector<HealthReport> reports;
  reports.reserve(entities_.size());

  for (auto& [_, e] : entities_) {
    e->Tick(ts);
    auto rep = e->GetHealthReport();
    reports.push_back(rep);
    phi_.ReportEntityHealth(rep);
  }

  system_state_ = AggregateSystemState(reports);
  phi_.SetState(system_state_);

  const auto sys_rep = BuildSystemReport(system_state_, reports);
  phi_.ReportHealth(sys_rep);
}


/**
 * @details Aggregates the system health state from all entity reports. Returns failed if any entity failed, degraded if any are degraded, running if any are running/ok, otherwise stopped.
 */
SystemHealthState HealthStateManager::AggregateSystemState(const std::vector<HealthReport>& entity_reports) const {
  bool any_running_or_ok = false;
  bool any_degraded = false;

  for (const auto& r : entity_reports) {
    switch (r.state) {
      case EntityHealthState::kFailed:
        return SystemHealthState::kFailed;
      case EntityHealthState::kDegraded:
        any_degraded = true;
        any_running_or_ok = true;
        break;
      case EntityHealthState::kOk:
        any_running_or_ok = true;
        break;
      case EntityHealthState::kStopped:
        break;
    }
  }

  if (any_degraded) return SystemHealthState::kDegraded;
  if (any_running_or_ok) return SystemHealthState::kRunning;
  return SystemHealthState::kStopped;
}


/**
 * @details Builds a system health report using the given state and all entity reports. Aggregates all violations from entities into the system report.
 */
HealthReport HealthStateManager::BuildSystemReport(SystemHealthState state,
                                                  const std::vector<HealthReport>& entity_reports) const {
  HealthReport sys;
  sys.entity_id = "SYSTEM";

  // Map system state to entity-like state field in report (simplification).
  switch (state) {
    case SystemHealthState::kRunning:  sys.state = EntityHealthState::kOk; break;
    case SystemHealthState::kDegraded: sys.state = EntityHealthState::kDegraded; break;
    case SystemHealthState::kFailed:   sys.state = EntityHealthState::kFailed; break;
    case SystemHealthState::kStopped:  sys.state = EntityHealthState::kStopped; break;
  }

  // Aggregate all violations from entities.
  for (const auto& r : entity_reports) {
    sys.violations.insert(sys.violations.end(), r.violations.begin(), r.violations.end());
  }
  return sys;
}

}  // namespace phm
