
/**
 * @file test_supervised_checkpoint.cpp
 * @brief Unit tests for the SupervisedCheckpoint class.
 */
#include <gtest/gtest.h>

#include "phm/supervised_entity.hpp"
#include "phm/supervised_checkpoint.hpp"
#include "phm/configs.hpp"

using namespace phm;


/**
 * @test Checks if calling Reached on a checkpoint delegates to the entity and keeps the entity state OK.
 */
TEST(SupervisedCheckpointTest, ReachedDelegatesToEntityAndKeepsEntityOk)
{
  // --- supervision configuration ---
  EntitySupervisionConfig cfg;
  cfg.logical = LogicalConfig{{"A", "B"}};

  // --- entity ---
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

