
/**
 * @file platform_health_interface.hpp
 * @brief Declaration of the PlatformHealthInterface for system health integration.
 */
#pragma once

#include "phm/types.hpp"

namespace phm {

/**
 * @brief Interface for integrating platform/system health reporting.
 */
class PlatformHealthInterface {
public:

  /**
   * @brief Virtual destructor.
   */
  virtual ~PlatformHealthInterface() = default;


  /**
   * @brief Sets the current system health state.
   * @param state The new system health state.
   */
  virtual void SetState(SystemHealthState state) = 0;

  /**
   * @brief Reports the overall system health.
   * @param system_report The health report for the system.
   */
  virtual void ReportHealth(const HealthReport& system_report) = 0;

  /**
   * @brief Reports the health of a specific entity.
   * @param entity_report The health report for the entity.
   */
  virtual void ReportEntityHealth(const HealthReport& entity_report) = 0;
};

}  // namespace phm
