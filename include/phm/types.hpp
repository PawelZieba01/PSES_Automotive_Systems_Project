
/**
 * @file types.hpp
 * @brief Common types, enums, and data structures used in the PHM module.
 */
#pragma once

#include <chrono>
#include <string>
#include <vector>

namespace phm {


/**
 * @brief Alias for time point used as a timestamp.
 */
using Timestamp = std::chrono::steady_clock::time_point;
/**
 * @brief Alias for entity identifier string.
 */
using EntityId = std::string;
/**
 * @brief Alias for checkpoint identifier string.
 */
using CheckpointId = std::string;


/**
 * @brief Types of checkpoints for supervision.
 */
enum class CheckpointType {
  kAlive,         ///< Alive/heartbeat checkpoint
  kLogical,       ///< Logical sequence checkpoint
  kDeadlineStart, ///< Deadline start checkpoint
  kDeadlineEnd    ///< Deadline end checkpoint
};


/**
 * @brief Status of the supervision engine.
 */
enum class SupervisionStatus {
  kOk,     ///< Supervision is OK
  kFailed  ///< Supervision failed
};


/**
 * @brief Health state of a supervised entity.
 */
enum class EntityHealthState {
  kOk,       ///< Entity is healthy
  kDegraded, ///< Entity is degraded
  kFailed,   ///< Entity has failed
  kStopped   ///< Entity is stopped
};


/**
 * @brief Health state of the overall system.
 */
enum class SystemHealthState {
  kRunning,   ///< System is running
  kDegraded,  ///< System is degraded
  kFailed,    ///< System has failed
  kStopped    ///< System is stopped
};


/**
 * @brief Types of supervision violations.
 */
enum class ViolationType {
  kLogical,   ///< Logical sequence violation
  kAlive,     ///< Alive/heartbeat violation
  kDeadline   ///< Deadline violation
};


/**
 * @brief Describes a single supervision violation.
 */
struct Violation {
  ViolationType type{};      ///< Type of violation
  std::string message;       ///< Description or message
  Timestamp timestamp{};     ///< Time of violation
};


/**
 * @brief Health report for an entity, including state and violations.
 */
struct HealthReport {
  EntityId entity_id;                    ///< Identifier of the entity
  EntityHealthState state{EntityHealthState::kStopped}; ///< Current health state
  std::vector<Violation> violations;     ///< List of violations
};

}  // namespace phm
