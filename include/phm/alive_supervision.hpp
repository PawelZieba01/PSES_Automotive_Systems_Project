
/**
 * @file alive_supervision.hpp
 * @brief Declaration of the AliveSupervision class for heartbeat/alive checking.
 */
#pragma once

#include "phm/configs.hpp"
#include "phm/types.hpp"
#include <optional>
#include <vector>

namespace phm {

/**
 * @brief Supervises heartbeat/alive signals for an entity.
 */
class AliveSupervision {
public:

  /**
   * @brief Constructor.
   * @param cfg Alive supervision configuration.
   */
  explicit AliveSupervision(AliveConfig cfg);


  /**
   * @brief Resets the alive supervision state.
   */
  void Reset();

  /**
   * @brief Reports a checkpoint occurrence for alive supervision.
   * @param entity_id The entity identifier.
   * @param checkpoint_id The checkpoint identifier.
   * @param ts The timestamp of the checkpoint.
   */
  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);

  /**
   * @brief Updates the alive supervision with the current time (checks for missed heartbeats).
   * @param entity_id The entity identifier.
   * @param now The current timestamp.
   */
  void Tick(const EntityId& entity_id, Timestamp now);


  /**
   * @brief Returns the current supervision status.
   * @return The current SupervisionStatus.
   */
  SupervisionStatus Status() const;

  /**
   * @brief Returns the list of detected violations.
   * @return Vector of violations.
   */
  const std::vector<Violation>& Violations() const;

private:
  AliveConfig cfg_; ///< Configuration for alive supervision
  std::optional<Timestamp> last_heartbeat_; ///< Timestamp of the last heartbeat
  SupervisionStatus status_{SupervisionStatus::kOk}; ///< Current supervision status
  std::vector<Violation> violations_; ///< List of detected violations
};

}  // namespace phm
