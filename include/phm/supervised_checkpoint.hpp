
/**
 * @file supervised_checkpoint.hpp
 * @brief Declaration of the SupervisedCheckpoint class.
 */
#pragma once

#include "phm/types.hpp"

namespace phm {

class SupervisedEntity;

/**
 * @brief Represents a checkpoint that is supervised as part of an entity.
 */
class SupervisedCheckpoint {
public:

  /**
   * @brief Constructor.
   * @param id Checkpoint identifier.
   * @param type Type of the checkpoint.
   * @param owner Pointer to the owning SupervisedEntity.
   */
  SupervisedCheckpoint(CheckpointId id, CheckpointType type, SupervisedEntity* owner);


  /**
   * @brief Returns the checkpoint identifier.
   */
  const CheckpointId& Id() const { return id_; }

  /**
   * @brief Returns the type of the checkpoint.
   */
  CheckpointType Type() const { return type_; }


  /**
   * @brief Marks the checkpoint as reached at the given timestamp.
   * @param ts The timestamp when the checkpoint was reached.
   * @note Does NOT communicate directly with the Health State Manager (HSM).
   */
  void Reached(Timestamp ts);

private:
  CheckpointId id_; ///< Identifier of the checkpoint
  CheckpointType type_; ///< Type of the checkpoint
  SupervisedEntity* owner_{nullptr}; ///< Pointer to the owning entity (lifetime managed by entity)
};

}  // namespace phm
