
/**
 * @file deadline_supervision.hpp
 * @brief Declaration of the DeadlineSupervision class for deadline-based supervision.
 */
#pragma once

#include "phm/configs.hpp"
#include "phm/types.hpp"
#include <optional>
#include <vector>

namespace phm {

/**
 * @brief Supervises deadline intervals between checkpoints for an entity.
 */
class DeadlineSupervision {
public:

  /**
   * @brief Constructor.
   * @param cfg Deadline supervision configuration.
   */
  explicit DeadlineSupervision(DeadlineConfig cfg);


  /**
   * @brief Resets the deadline supervision state.
   */
  void Reset();

  /**
   * @brief Reports a checkpoint occurrence for deadline supervision.
   * @param entity_id The entity identifier.
   * @param checkpoint_id The checkpoint identifier.
   * @param ts The timestamp of the checkpoint.
   */
  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);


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
  DeadlineConfig cfg_; ///< Configuration for deadline supervision
  std::optional<Timestamp> start_ts_; ///< Timestamp of the start checkpoint
  SupervisionStatus status_{SupervisionStatus::kOk}; ///< Current supervision status
  std::vector<Violation> violations_; ///< List of detected violations
};

}  // namespace phm
