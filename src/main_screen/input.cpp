#include "main_screen/input.h"

#include "key_map/key_map.h"
#include "main_screen/render.h"
#include "state_machine/game_state.h"

#include "raylib.h"

namespace c4wt {
namespace main_screen {

static void change_game_state() {
  if (active_button >= static_cast<size_t>(button_idx::exercise_normal) &&
      active_button <= static_cast<size_t>(button_idx::play_side)) {
    auto play_mode = game_play::core::matrix::play_mode::normal;
    if (active_button == static_cast<size_t>(button_idx::play_side)) {
      play_mode = game_play::core::matrix::play_mode::fill_side;
    } else if (active_button == static_cast<size_t>(button_idx::play_middle)) {
      play_mode = game_play::core::matrix::play_mode::fill_middle;
    }
    game_state::change_to_game_play(play_mode);
  } else {
    if (active_button == static_cast<size_t>(button_idx::key_config)) {
      game_state::change_to_key_config();
    }
  }
}

static void handle_mouse() {
  const bool left_btn_release = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
  const auto &render_data = get_data();
  auto pos = GetMousePosition();
  for (auto i = 0z; i < render_data.size(); ++i) {
    const auto &item = render_data[i];
    if (CheckCollisionPointRec(pos, item.rect)) {
      active_button = i;
      if (left_btn_release) {
        change_game_state();
      }
    }
  }
}

static void handle_keyboard() {
  if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
    if (active_button == 0) {
      active_button = static_cast<size_t>(button_idx::MAX) - 1;
    } else {
      --active_button;
    }
  }
  if (IsKeyPressed(KEY_DOWN) ||
      IsKeyPressed(
          key_map::key_map[static_cast<uint8_t>(key_map::key::move_down)])) {
    if (active_button >= static_cast<size_t>(button_idx::MAX) - 1) {
      active_button = 0;
    } else {
      ++active_button;
    }
  }
  if (IsKeyPressed(KEY_ENTER) ||
      IsKeyPressed(
          key_map::key_map[static_cast<uint8_t>(key_map::key::move_bottom)])) {
    change_game_state();
  }
  if (auto key = GetKeyPressed(); key == KEY_ESCAPE) {
    game_state::running = false;
  }
}

void handle_input() {
  handle_mouse();
  handle_keyboard();
}

} // namespace main_screen
} // namespace c4wt