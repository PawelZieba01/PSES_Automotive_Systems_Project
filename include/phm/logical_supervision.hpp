#pragma once

#include "phm/configs.hpp"
#include "phm/types.hpp"
#include <optional>
#include <vector>

namespace phm {

class LogicalSupervision {
public:
  explicit LogicalSupervision(LogicalConfig cfg);

  void Reset();
  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);

  SupervisionStatus Status() const;
  const std::vector<Violation>& Violations() const;

private:
  LogicalConfig cfg_;
  std::size_t expected_index_{0};
  SupervisionStatus status_{SupervisionStatus::kOk};
  std::vector<Violation> violations_;
};

}  // namespace phm
