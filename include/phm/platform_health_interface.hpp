#pragma once

#include "phm/types.hpp"

namespace phm {

class PlatformHealthInterface {
public:
  virtual ~PlatformHealthInterface() = default;

  virtual void SetState(SystemHealthState state) = 0;
  virtual void ReportHealth(const HealthReport& system_report) = 0;
  virtual void ReportEntityHealth(const HealthReport& entity_report) = 0;
};

}  // namespace phm
