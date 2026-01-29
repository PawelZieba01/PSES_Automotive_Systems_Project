
/**
 * @file configs.hpp
 * @brief Configuration structures for supervision types in PHM.
 */
#pragma once

#include "phm/types.hpp"
#include <chrono>
#include <optional>
#include <vector>

namespace phm {


/**
 * @brief Configuration for logical supervision (sequence of checkpoints).
 */
struct LogicalConfig {
  /**
   * @brief Expected sequence of checkpoint IDs (e.g. {"A","B","C"}).
   */
  std::vector<CheckpointId> sequence;
};


/**
 * @brief Configuration for alive/heartbeat supervision.
 */
struct AliveConfig {
  /**
   * @brief Heartbeat checkpoint ID (e.g. "HB").
   */
  CheckpointId heartbeat_checkpoint;
  /**
   * @brief Maximum allowed silence (no heartbeat) in milliseconds.
   */
  std::chrono::milliseconds max_silence{1000};
};


/**
 * @brief Configuration for deadline supervision (interval between two checkpoints).
 */
struct DeadlineConfig {
  /**
   * @brief Start checkpoint ID.
   */
  CheckpointId start_checkpoint;
  /**
   * @brief End checkpoint ID.
   */
  CheckpointId end_checkpoint;
  /**
   * @brief Maximum allowed duration between start and end in milliseconds.
   */
  std::chrono::milliseconds max_duration{1000};
};


/**
 * @brief Aggregated configuration for all supervision types for an entity.
 */
struct EntitySupervisionConfig {
  /**
   * @brief Optional logical supervision configuration.
   */
  std::optional<LogicalConfig> logical;
  /**
   * @brief Optional alive/heartbeat supervision configuration.
   */
  std::optional<AliveConfig> alive;
  /**
   * @brief Optional deadline supervision configuration.
   */
  std::optional<DeadlineConfig> deadline;
};

}  // namespace phm
