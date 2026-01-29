
/**
 * @file test_deadline_supervision.cpp
 * @brief Unit tests for the DeadlineSupervision class.
 */
#include <gtest/gtest.h>
#include "phm/deadline_supervision.hpp"

using namespace phm;
using namespace std::chrono;


/**
 * @test Checks if exceeding the maximum allowed duration between checkpoints results in a failure and deadline violation.
 */
TEST(DeadlineSupervisionTest, ExceedingMaxDurationFails) {
  DeadlineSupervision sup(DeadlineConfig{"START","END", 100ms});
  const EntityId eid = "E1";

  const auto t0 = Timestamp{} + 0ms;
  const auto t1 = Timestamp{} + 150ms;

  sup.ReportCheckpoint(eid, "START", t0);
  sup.ReportCheckpoint(eid, "END", t1);

  EXPECT_EQ(sup.Status(), SupervisionStatus::kFailed);
  ASSERT_FALSE(sup.Violations().empty());
  EXPECT_EQ(sup.Violations().front().type, ViolationType::kDeadline);
}
