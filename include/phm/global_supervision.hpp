#pragma once

#include "phm/alive_supervision.hpp"
#include "phm/configs.hpp"
#include "phm/deadline_supervision.hpp"
#include "phm/logical_supervision.hpp"
#include "phm/types.hpp"
#include <map>
#include <memory>
#include <vector>

namespace phm {

// Engine used internally by SupervisedEntity.
// HSM MUST NOT talk to this directly.
class GlobalSupervision {
public:
  explicit GlobalSupervision(EntitySupervisionConfig cfg);

  void Reset();

  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);
  void Tick(const EntityId& entity_id, Timestamp now);

  SupervisionStatus GetLatestSupervisionStatus(const EntityId& entity_id) const;
  std::vector<Violation> GetViolations(const EntityId& entity_id) const;

private:
  EntitySupervisionConfig cfg_;

  std::unique_ptr<LogicalSupervision> logical_;
  std::unique_ptr<AliveSupervision> alive_;
  std::unique_ptr<DeadlineSupervision> deadline_;
};

}  // namespace phm
