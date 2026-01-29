#pragma once

#include "phm/configs.hpp"
#include "phm/global_supervision.hpp"
#include "phm/supervised_checkpoint.hpp"
#include "phm/types.hpp"
#include <map>
#include <memory>
#include <optional>
#include <vector>


/**
 * @file supervised_entity.hpp
 * @brief Declarations of classes related to supervised entity.
 */
namespace phm {

/**
 * @brief Interface for a supervised entity.
 */
class ISupervisedEntity {
public:
  /**
   * @brief Virtual destructor.
   */
  virtual ~ISupervisedEntity() = default;

  /**
   * @brief Returns the entity identifier.
   */
  virtual const EntityId& Id() const = 0;

  /** Starts supervision of the entity. */
  virtual void StartSupervision() = 0;
  /** Stops supervision of the entity. */
  virtual void StopSupervision() = 0;

  /** Registers a checkpoint. */
  virtual void RegisterCheckpoint(const CheckpointId& checkpoint_id, CheckpointType type) = 0;
  /** Reports a checkpoint. */
  virtual void ReportCheckpoint(const CheckpointId& checkpoint_id, Timestamp ts) = 0;
  /** Updates supervision based on time. */
  virtual void Tick(Timestamp ts) = 0;

  /** Returns the health report of the entity. */
  virtual HealthReport GetHealthReport() const = 0;
  /** Returns the health state of the entity. */
  virtual EntityHealthState GetEntityState() const = 0;
};

/**
 * @brief Class implementing a supervised entity.
 */
class SupervisedEntity final : public ISupervisedEntity {
public:
  /**
   * @brief Constructor.
   * @param id Entity identifier.
   * @param cfg Supervision configuration for the entity.
   */
  SupervisedEntity(EntityId id, EntitySupervisionConfig cfg);

  /** @copydoc ISupervisedEntity::Id */
  const EntityId& Id() const override { return id_; }

  void StartSupervision() override; ///< Starts supervision
  void StopSupervision() override;  ///< Stops supervision

  void RegisterCheckpoint(const CheckpointId& checkpoint_id, CheckpointType type) override; ///< Registers a checkpoint
  void ReportCheckpoint(const CheckpointId& checkpoint_id, Timestamp ts) override; ///< Reports a checkpoint
  void Tick(Timestamp ts) override; ///< Updates supervision

  HealthReport GetHealthReport() const override; ///< Returns health report
  EntityHealthState GetEntityState() const override; ///< Returns health state

  // Convenience for app-side usage:
  /**
   * @brief Returns a pointer to the checkpoint with the given id.
   */
  SupervisedCheckpoint* GetCheckpoint(const CheckpointId& id);

private:
  /**
   * @brief Maps engine status to entity state.
   */
  EntityHealthState MapEngineToEntityState(SupervisionStatus st,
                                          const std::vector<Violation>& violations) const;

  EntityId id_;
  bool supervision_active_{false};

  GlobalSupervision engine_;
  std::map<CheckpointId, SupervisedCheckpoint> checkpoints_;

  // cached latest (so GetHealthReport is cheap)
  mutable HealthReport last_report_;
};

}  // namespace phm
