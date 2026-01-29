#include "phm/supervised_checkpoint.hpp"
#include "phm/supervised_entity.hpp"

namespace phm {


/**
 * @details Initializes the SupervisedCheckpoint with the given id, type, and owner entity pointer.
 */
SupervisedCheckpoint::SupervisedCheckpoint(CheckpointId id, CheckpointType type, SupervisedEntity* owner)
  : id_(std::move(id)), type_(type), owner_(owner) {}


/**
 * @details Delegates the checkpoint reached event to the owner entity, if present.
 */
void SupervisedCheckpoint::Reached(Timestamp ts) {
  if (!owner_) return;
  owner_->ReportCheckpoint(id_, ts);
}

}  // namespace phm
