
/**
 * @file health_state_manager.hpp
 * @brief Declaration of the HealthStateManager class for system health aggregation and reporting.
 */
#pragma once

#include "phm/platform_health_interface.hpp"
#include "phm/supervised_entity.hpp"
#include "phm/types.hpp"
#include <map>
#include <memory>
#include <vector>

namespace phm {

/**
 * @brief Manages and aggregates health state of supervised entities and reports system health.
 */
class HealthStateManager {
public:

  /**
   * @brief Constructor.
   * @param phi Reference to the platform health interface for reporting.
   */
  explicit HealthStateManager(PlatformHealthInterface& phi);


  /**
   * @brief Registers a supervised entity for health management.
   * @param entity Shared pointer to the entity to register.
   */
  void RegisterEntity(std::shared_ptr<ISupervisedEntity> entity);


  /**
   * @brief Starts supervision for all registered entities.
   */
  void StartAll();

  /**
   * @brief Stops supervision for all registered entities.
   */
  void StopAll();


  /**
   * @brief Performs a periodic cycle: ticks entities, collects reports, aggregates system state, and reports outward.
   * @param ts The current timestamp for the cycle.
   */
  void TickAndCollect(Timestamp ts);


  /**
   * @brief Returns the current system health state.
   * @return The current SystemHealthState.
   */
  SystemHealthState GetSystemState() const { return system_state_; }

private:
  /**
   * @brief Aggregates the system health state from all entity reports.
   * @param entity_reports Vector of health reports from all entities.
   * @return Aggregated SystemHealthState.
   */
  SystemHealthState AggregateSystemState(const std::vector<HealthReport>& entity_reports) const;

  /**
   * @brief Builds a system health report from the given state and entity reports.
   * @param state The system health state.
   * @param entity_reports Vector of health reports from all entities.
   * @return HealthReport for the system.
   */
  HealthReport BuildSystemReport(SystemHealthState state,
                                const std::vector<HealthReport>& entity_reports) const;

  PlatformHealthInterface& phi_; ///< Reference to the platform health interface
  std::map<EntityId, std::shared_ptr<ISupervisedEntity>> entities_; ///< Registered entities
  SystemHealthState system_state_{SystemHealthState::kStopped}; ///< Current system health state
};

}  // namespace phm
