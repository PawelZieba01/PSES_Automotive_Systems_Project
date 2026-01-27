#pragma once

#include "phm/types.hpp"

namespace phm {

class SupervisedEntity;

class SupervisedCheckpoint {
public:
  SupervisedCheckpoint(CheckpointId id, CheckpointType type, SupervisedEntity* owner);

  const CheckpointId& Id() const { return id_; }
  CheckpointType Type() const { return type_; }

  // Does NOT talk to HSM directly.
  void Reached(Timestamp ts);

private:
  CheckpointId id_;
  CheckpointType type_;
  SupervisedEntity* owner_{nullptr}; // owner lives longer (entity owns checkpoints)
};

}  // namespace phm
