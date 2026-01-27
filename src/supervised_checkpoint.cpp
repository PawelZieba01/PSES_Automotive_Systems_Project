#include "phm/supervised_checkpoint.hpp"
#include "phm/supervised_entity.hpp"

namespace phm {

SupervisedCheckpoint::SupervisedCheckpoint(CheckpointId id, CheckpointType type, SupervisedEntity* owner)
    : id_(std::move(id)), type_(type), owner_(owner) {}

void SupervisedCheckpoint::Reached(Timestamp ts) {
  if (!owner_) return;
  owner_->ReportCheckpoint(id_, ts);
}

}  // namespace phm
