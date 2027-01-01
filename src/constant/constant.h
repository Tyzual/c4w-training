#pragma once

#include <cstdint>

namespace c4wt {
namespace constant {
constexpr uint32_t SCREEN_WIDTH = 1600;
constexpr uint32_t SCREEN_HEIGHT = 900;
constexpr char PROJECT_NAME[] = "c4wt";
constexpr uint32_t FPS = 120;
constexpr uint32_t BLOCK_CNT = 7;
constexpr uint32_t CANDIDATE_BLOCK_CNT = 2 * BLOCK_CNT;

constexpr float STICK_DEAD_ZONE = 0.1f;
} // namespace constant

} // namespace c4wt
