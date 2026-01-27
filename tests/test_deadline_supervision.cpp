#include <gtest/gtest.h>
#include "phm/deadline_supervision.hpp"

using namespace phm;
using namespace std::chrono;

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
