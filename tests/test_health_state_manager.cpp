
/**
 * @file test_health_state_manager.cpp
 * @brief Unit tests for the HealthStateManager class.
 */
#include <gtest/gtest.h>
#include "phm/health_state_manager.hpp"
#include <vector>

using namespace phm;
using namespace std::chrono;

/**
 * @brief Fake implementation of PlatformHealthInterface for testing purposes.
 */
class FakePlatformHealth : public PlatformHealthInterface {
public:
  void SetState(SystemHealthState state) override {
    states.push_back(state);
    last_state = state;
  }
  void ReportHealth(const HealthReport& system_report) override {
    system_reports.push_back(system_report);
  }
  void ReportEntityHealth(const HealthReport& entity_report) override {
    entity_reports.push_back(entity_report);
  }

  std::vector<SystemHealthState> states;
  SystemHealthState last_state{SystemHealthState::kStopped};
  std::vector<HealthReport> system_reports;
  std::vector<HealthReport> entity_reports;
};

/**
 * @test Checks if entities can be registered and start/stop calls work as expected.
 */
TEST(HealthStateManagerTest, RegistersEntitiesAndStartStopCallsWork) {
  FakePlatformHealth phi;
  HealthStateManager hsm(phi);

  EntitySupervisionConfig cfg;
  auto e1 = std::make_shared<SupervisedEntity>("E1", cfg);
  auto e2 = std::make_shared<SupervisedEntity>("E2", cfg);

  hsm.RegisterEntity(e1);
  hsm.RegisterEntity(e2);

  hsm.StartAll();
  EXPECT_EQ(hsm.GetSystemState(), SystemHealthState::kRunning);

  hsm.StopAll();
  EXPECT_EQ(hsm.GetSystemState(), SystemHealthState::kStopped);

  ASSERT_FALSE(phi.states.empty());
  EXPECT_EQ(phi.states.front(), SystemHealthState::kRunning);
  EXPECT_EQ(phi.states.back(), SystemHealthState::kStopped);
}

/**
 * @test Checks if the system state is set to failed if any entity fails and if reporting via interface works.
 */
TEST(HealthStateManagerTest, AggregatesSystemFailedIfAnyEntityFailedAndReportsViaInterface) {
  FakePlatformHealth phi;
  HealthStateManager hsm(phi);

  // E1 will fail due to logical supervision.
  EntitySupervisionConfig cfg1;
  cfg1.logical = LogicalConfig{{"A","B"}};
  auto e1 = std::make_shared<SupervisedEntity>("E1", cfg1);
  e1->RegisterCheckpoint("A", CheckpointType::kLogical);
  e1->RegisterCheckpoint("B", CheckpointType::kLogical);

  // E2 OK.
  EntitySupervisionConfig cfg2;
  auto e2 = std::make_shared<SupervisedEntity>("E2", cfg2);

  hsm.RegisterEntity(e1);
  hsm.RegisterEntity(e2);

  hsm.StartAll();

  const auto t0 = Timestamp{} + 0ms;
  e1->ReportCheckpoint("A", t0);
  e1->ReportCheckpoint("A", t0); // invalid -> FAIL

  hsm.TickAndCollect(Timestamp{} + 10ms);

  EXPECT_EQ(hsm.GetSystemState(), SystemHealthState::kFailed);
  EXPECT_EQ(phi.last_state, SystemHealthState::kFailed);

  // It reports each entity and then system.
  ASSERT_GE(phi.entity_reports.size(), 2u);
  ASSERT_GE(phi.system_reports.size(), 1u);
  EXPECT_EQ(phi.system_reports.back().entity_id, "SYSTEM");
  EXPECT_EQ(phi.system_reports.back().state, EntityHealthState::kFailed);
}
