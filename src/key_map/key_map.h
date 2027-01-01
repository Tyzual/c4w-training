#pragma once

#include <array>

namespace c4wt {
namespace key_map {

constexpr int gamepad_idx = 0;

enum class key {
  move_left = 0,
  move_right,
  move_down,
  move_bottom,
  rotate_clock_wise,
  rotate_counter_clock_wise,
  hold,
  reset,
  ret,
  MAX,
};

extern std::array<int, static_cast<size_t>(key::MAX)> key_map;

void init();
void save_config();

} // namespace key_map
} // namespace c4wt