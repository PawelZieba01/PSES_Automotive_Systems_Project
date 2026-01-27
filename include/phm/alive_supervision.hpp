#pragma once

#include "phm/configs.hpp"
#include "phm/types.hpp"
#include <optional>
#include <vector>

namespace phm {

class AliveSupervision {
public:
  explicit AliveSupervision(AliveConfig cfg);

  void Reset();
  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);
  void Tick(const EntityId& entity_id, Timestamp now);

  SupervisionStatus Status() const;
  const std::vector<Violation>& Violations() const;

private:
  AliveConfig cfg_;
  std::optional<Timestamp> last_heartbeat_;
  SupervisionStatus status_{SupervisionStatus::kOk};
  std::vector<Violation> violations_;
};

}  // namespace phm
