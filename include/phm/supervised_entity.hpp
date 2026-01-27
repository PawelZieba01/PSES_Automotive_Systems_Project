#pragma once

#include "phm/configs.hpp"
#include "phm/global_supervision.hpp"
#include "phm/supervised_checkpoint.hpp"
#include "phm/types.hpp"
#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace phm {

class ISupervisedEntity {
public:
  virtual ~ISupervisedEntity() = default;

  virtual const EntityId& Id() const = 0;

  virtual void StartSupervision() = 0;
  virtual void StopSupervision() = 0;

  virtual void RegisterCheckpoint(const CheckpointId& checkpoint_id, CheckpointType type) = 0;
  virtual void ReportCheckpoint(const CheckpointId& checkpoint_id, Timestamp ts) = 0;
  virtual void Tick(Timestamp ts) = 0;

  virtual HealthReport GetHealthReport() const = 0;
  virtual EntityHealthState GetEntityState() const = 0;
};

class SupervisedEntity final : public ISupervisedEntity {
public:
  SupervisedEntity(EntityId id, EntitySupervisionConfig cfg);

  const EntityId& Id() const override { return id_; }

  void StartSupervision() override;
  void StopSupervision() override;

  void RegisterCheckpoint(const CheckpointId& checkpoint_id, CheckpointType type) override;
  void ReportCheckpoint(const CheckpointId& checkpoint_id, Timestamp ts) override;
  void Tick(Timestamp ts) override;

  HealthReport GetHealthReport() const override;
  EntityHealthState GetEntityState() const override;

  // Convenience for app-side usage:
  SupervisedCheckpoint* GetCheckpoint(const CheckpointId& id);

private:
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
