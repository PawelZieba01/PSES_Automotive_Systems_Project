#pragma once

#include "phm/platform_health_interface.hpp"
#include "phm/supervised_entity.hpp"
#include "phm/types.hpp"
#include <map>
#include <memory>
#include <vector>

namespace phm {

class HealthStateManager {
public:
  explicit HealthStateManager(PlatformHealthInterface& phi);

  void RegisterEntity(std::shared_ptr<ISupervisedEntity> entity);

  void StartAll();
  void StopAll();

  // Typical periodic cycle: tick supervised entities, poll their reports, aggregate system state, report outward.
  void TickAndCollect(Timestamp ts);

  SystemHealthState GetSystemState() const { return system_state_; }

private:
  SystemHealthState AggregateSystemState(const std::vector<HealthReport>& entity_reports) const;
  HealthReport BuildSystemReport(SystemHealthState state,
                                const std::vector<HealthReport>& entity_reports) const;

  PlatformHealthInterface& phi_;
  std::map<EntityId, std::shared_ptr<ISupervisedEntity>> entities_;
  SystemHealthState system_state_{SystemHealthState::kStopped};
};

}  // namespace phm
