#include <gtest/gtest.h>
#include "phm/logical_supervision.hpp"

using namespace phm;

TEST(LogicalSupervisionTest, GoodSequenceIsOk) {
  LogicalSupervision sup(LogicalConfig{{"A","B","C"}});
  const EntityId eid = "E1";
  const Timestamp t0{};

  sup.ReportCheckpoint(eid, "A", t0);
  sup.ReportCheckpoint(eid, "B", t0);
  sup.ReportCheckpoint(eid, "C", t0);

  EXPECT_EQ(sup.Status(), SupervisionStatus::kOk);
  EXPECT_TRUE(sup.Violations().empty());
}

TEST(LogicalSupervisionTest, BadSequenceFails) {
  LogicalSupervision sup(LogicalConfig{{"A","B","C"}});
  const EntityId eid = "E1";
  const Timestamp t0{};

  sup.ReportCheckpoint(eid, "A", t0);
  sup.ReportCheckpoint(eid, "C", t0); // expected B

  EXPECT_EQ(sup.Status(), SupervisionStatus::kFailed);
  ASSERT_FALSE(sup.Violations().empty());
  EXPECT_EQ(sup.Violations().front().type, ViolationType::kLogical);
}
