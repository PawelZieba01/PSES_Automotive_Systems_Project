#pragma once

#include "phm/types.hpp"
#include <chrono>
#include <optional>
#include <vector>

namespace phm {

struct LogicalConfig {
  // Expected sequence, e.g. {"A","B","C"}.
  std::vector<CheckpointId> sequence;
};

struct AliveConfig {
  // Heartbeat checkpoint id, e.g. "HB".
  CheckpointId heartbeat_checkpoint;
  std::chrono::milliseconds max_silence{1000};
};

struct DeadlineConfig {
  CheckpointId start_checkpoint;
  CheckpointId end_checkpoint;
  std::chrono::milliseconds max_duration{1000};
};

struct EntitySupervisionConfig {
  std::optional<LogicalConfig> logical;
  std::optional<AliveConfig> alive;
  std::optional<DeadlineConfig> deadline;
};

}  // namespace phm
