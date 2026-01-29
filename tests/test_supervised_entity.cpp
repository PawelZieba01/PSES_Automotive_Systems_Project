
/**
 * @file test_supervised_entity.cpp
 * @brief Unit tests for the SupervisedEntity class.
 */
#include <gtest/gtest.h>
#include "phm/supervised_entity.hpp"

using namespace phm;
using namespace std::chrono;


/**
 * @test Checks if reporting a checkpoint updates the entity state according to the engine.
 */
TEST(SupervisedEntityTest, ReportingCheckpointUpdatesEntityStateBasedOnEngine) {
  EntitySupervisionConfig cfg;
  cfg.logical = LogicalConfig{{"A","B"}};

  SupervisedEntity e("E1", cfg);
  e.RegisterCheckpoint("A", CheckpointType::kLogical);
  e.RegisterCheckpoint("B", CheckpointType::kLogical);

  e.StartSupervision();

  const auto t0 = Timestamp{} + 0ms;
  e.ReportCheckpoint("A", t0);
  EXPECT_EQ(e.GetEntityState(), EntityHealthState::kOk);

  e.ReportCheckpoint("A", t0); // expected B -> logical fail
  EXPECT_EQ(e.GetEntityState(), EntityHealthState::kFailed);

  auto rep = e.GetHealthReport();
  EXPECT_EQ(rep.entity_id, "E1");
  EXPECT_FALSE(rep.violations.empty());
}
