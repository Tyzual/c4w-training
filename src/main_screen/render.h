#pragma once

#include "raylib.h"

#include <array>
#include <string>

namespace c4wt {
namespace main_screen {
void render();
extern Rectangle start_btn_rect;
extern Rectangle conf_btn_rect;

struct data_item {
  std::u8string label;
  Rectangle rect;
};

enum class button_idx {
  exercise_normal = 0,
  exercise_middle,
  exercise_side,
  key_config,
  MAX,
};

extern const std::array<data_item, static_cast<size_t>(button_idx::MAX)> &get_data();
extern size_t active_button;

} // namespace main_screen
} // namespace c4wt