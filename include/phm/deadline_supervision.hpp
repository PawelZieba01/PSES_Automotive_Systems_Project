#pragma once

#include "phm/configs.hpp"
#include "phm/types.hpp"
#include <optional>
#include <vector>

namespace phm {

class DeadlineSupervision {
public:
  explicit DeadlineSupervision(DeadlineConfig cfg);

  void Reset();
  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);

  SupervisionStatus Status() const;
  const std::vector<Violation>& Violations() const;

private:
  DeadlineConfig cfg_;
  std::optional<Timestamp> start_ts_;
  SupervisionStatus status_{SupervisionStatus::kOk};
  std::vector<Violation> violations_;
};

}  // namespace phm
