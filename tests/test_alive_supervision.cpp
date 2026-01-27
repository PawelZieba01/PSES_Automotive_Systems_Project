#include <gtest/gtest.h>
#include "phm/alive_supervision.hpp"

using namespace phm;
using namespace std::chrono;

TEST(AliveSupervisionTest, MissingHeartbeatFailsAfterMaxSilence) {
  AliveSupervision sup(AliveConfig{"HB", 100ms});
  const EntityId eid = "E1";

  const auto t0 = Timestamp{} + 0ms;
  const auto t1 = Timestamp{} + 50ms;
  const auto t2 = Timestamp{} + 200ms;

  sup.ReportCheckpoint(eid, "HB", t0);
  sup.Tick(eid, t1);
  EXPECT_EQ(sup.Status(), SupervisionStatus::kOk);

  sup.Tick(eid, t2);
  EXPECT_EQ(sup.Status(), SupervisionStatus::kFailed);
  ASSERT_FALSE(sup.Violations().empty());
  EXPECT_EQ(sup.Violations().front().type, ViolationType::kAlive);
}
