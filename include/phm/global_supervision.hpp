
/**
 * @file global_supervision.hpp
 * @brief Declaration of the GlobalSupervision class for combining all supervision types.
 */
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

/**
 * @brief Engine used internally by SupervisedEntity to combine all supervision types.
 */
class GlobalSupervision {
public:

  /**
   * @brief Constructor.
   * @param cfg Configuration for entity supervision.
   */
  explicit GlobalSupervision(EntitySupervisionConfig cfg);


  /**
   * @brief Resets the internal state of all supervision engines.
   */
  void Reset();


  /**
   * @brief Reports a checkpoint occurrence to the supervision engines.
   * @param entity_id The entity identifier.
   * @param checkpoint_id The checkpoint identifier.
   * @param ts The timestamp of the checkpoint.
   */
  void ReportCheckpoint(const EntityId& entity_id, const CheckpointId& checkpoint_id, Timestamp ts);

  /**
   * @brief Updates the supervision engines with the current time.
   * @param entity_id The entity identifier.
   * @param now The current timestamp.
   */
  void Tick(const EntityId& entity_id, Timestamp now);


  /**
   * @brief Returns the latest supervision status for the given entity.
   * @param entity_id The entity identifier.
   * @return The latest SupervisionStatus.
   */
  SupervisionStatus GetLatestSupervisionStatus(const EntityId& entity_id) const;

  /**
   * @brief Returns the list of violations for the given entity.
   * @param entity_id The entity identifier.
   * @return Vector of violations.
   */
  std::vector<Violation> GetViolations(const EntityId& entity_id) const;

private:
  EntitySupervisionConfig cfg_; ///< Configuration for entity supervision

  std::unique_ptr<LogicalSupervision> logical_; ///< Logical supervision engine
  std::unique_ptr<AliveSupervision> alive_;     ///< Alive supervision engine
  std::unique_ptr<DeadlineSupervision> deadline_; ///< Deadline supervision engine
};

}  // namespace phm
