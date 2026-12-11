#pragma once

#include <array>

namespace c4wt {
namespace input {
void handle_input();

namespace key_config {
enum class key {
  move_left = 0,
  move_right,
  move_down,
  move_bottom,
  rotate_clock_wise,
  rotate_counter_clock_wise,
  hold,
  MAX,
};

extern std::array<int, static_cast<size_t>(key::MAX)> key_map;

void init();
}
} // namespace input
} // namespace c4wt
