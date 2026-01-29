
/**
 * @file logical_supervision.hpp
 * @brief Declaration of the LogicalSupervision class for logical sequence checking.
 */
#pragma once

#include "phm/configs.hpp"
#include "phm/types.hpp"
#include <optional>
#include <vector>

namespace phm {

/**
 * @brief Supervises a logical sequence of checkpoints for an entity.
 */
class LogicalSupervision {
public:

  /**
   * @brief Constructor.
   * @param cfg Logical supervision configuration.
   */
  explicit LogicalSupervision(LogicalConfig cfg);


  /**
   * @brief Resets the logical supervision state.
   */
  void Reset();

  /**
   * @brief Reports a checkpoint occurrence for logical supervision.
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
  LogicalConfig cfg_; ///< Configuration for logical supervision
  std::size_t expected_index_{0}; ///< Index of the next expected checkpoint
  SupervisionStatus status_{SupervisionStatus::kOk}; ///< Current supervision status
  std::vector<Violation> violations_; ///< List of detected violations
};

}  // namespace phm
