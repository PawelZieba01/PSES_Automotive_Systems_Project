#include <gtest/gtest.h>

#include "phm/supervised_entity.hpp"
#include "phm/supervised_checkpoint.hpp"
#include "phm/configs.hpp"

using namespace phm;

TEST(SupervisedCheckpointTest, ReachedDelegatesToEntityAndKeepsEntityOk)
{
  // --- konfiguracja supervision ---
  EntitySupervisionConfig cfg;
  cfg.logical = LogicalConfig{{"A", "B"}};

  // --- encja ---
  SupervisedEntity entity{"Entity1", cfg};
  entity.StartSupervision();

  // --- checkpoint ---
  SupervisedCheckpoint checkpoint{
      "A",
      CheckpointType::kLogical,
      &entity
  };

  auto t0 = std::chrono::steady_clock::now();

  // --- ACT ---
  checkpoint.Reached(t0);

  // --- ASSERT ---
  EXPECT_EQ(entity.GetEntityState(), EntityHealthState::kOk);
}

