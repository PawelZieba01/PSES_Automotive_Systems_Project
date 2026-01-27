#pragma once

#include <chrono>
#include <string>
#include <vector>

namespace phm {

using Timestamp = std::chrono::steady_clock::time_point;
using EntityId = std::string;
using CheckpointId = std::string;

enum class CheckpointType {
  kAlive,
  kLogical,
  kDeadlineStart,
  kDeadlineEnd
};

enum class SupervisionStatus {
  kOk,
  kFailed
};

enum class EntityHealthState {
  kOk,
  kDegraded,
  kFailed,
  kStopped
};

enum class SystemHealthState {
  kRunning,
  kDegraded,
  kFailed,
  kStopped
};

enum class ViolationType {
  kLogical,
  kAlive,
  kDeadline
};

struct Violation {
  ViolationType type{};
  std::string message;
  Timestamp timestamp{};
};

struct HealthReport {
  EntityId entity_id;
  EntityHealthState state{EntityHealthState::kStopped};
  std::vector<Violation> violations;
};

}  // namespace phm
