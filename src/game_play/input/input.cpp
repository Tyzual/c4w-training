#include "game_play/input/input.h"

#include "game_play/core/playground.h"
#include "state_machine/game_state.h"
#include "key_map/key_map.h"

#include "raylib.h"

#include <filesystem>
#include <fstream>

namespace c4wt {
namespace game_play {
namespace input {

static float key_pressed_duration = 0;

// seconds
constexpr float MOVE_THRSHOLD = 0.05;
constexpr float FIST_LOCK_THRESHOLD = 0.15;
static float move_threshold = FIST_LOCK_THRESHOLD;

static bool first_locked = false;

void handle_input() {
  const bool left_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_left)]);
  const bool right_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_right)]);
  const bool rotate_clock_wite_key_pressed =
      IsKeyPressed(key_map::keyboard[static_cast<uint8_t>(
          key_map::key::rotate_clock_wise)]);
  const bool rotate_conter_clock_wite_key_pressed =
      IsKeyPressed(key_map::keyboard[static_cast<uint8_t>(
          key_map::key::rotate_counter_clock_wise)]);
  const bool reset_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::reset)]);
  const bool move_down_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_down)]);
  const bool hold_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::hold)]);
  const bool move_bottom_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_bottom)]);
  const bool ret_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::ret)]);
  const bool left_key_down = IsKeyDown(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_left)]);
  const bool right_key_down = IsKeyDown(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_right)]);
  const bool move_down_key_down = IsKeyDown(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_down)]);

  const bool is_left_key_released = IsKeyReleased(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_left)]);
  const bool is_right_key_released = IsKeyReleased(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_right)]);

  const bool is_down_key_released = IsKeyReleased(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_down)]);

  if (is_left_key_released || is_right_key_released || is_down_key_released) {
    key_pressed_duration = 0;
    first_locked = false;
    move_threshold = FIST_LOCK_THRESHOLD;
  }

  if (left_key_down || right_key_down || move_down_key_down) {
    key_pressed_duration += GetFrameTime();

    if (key_pressed_duration >= move_threshold) {
      key_pressed_duration -= move_threshold;
      if (!first_locked) {
        move_threshold = MOVE_THRSHOLD;
        first_locked = true;
      }
      if (left_key_down) {
        move_active_block(core::matrix::move_direction::left);
      } else if (right_key_down) {
        move_active_block(core::matrix::move_direction::right);
      } else if (move_down_key_down) {
        move_active_block(core::matrix::move_direction::down);
      }
    }
  }

  if (left_key_pressed) {
    move_active_block(core::matrix::move_direction::left);
  }

  if (right_key_pressed) {
    move_active_block(core::matrix::move_direction::right);
  }

  if (move_down_key_pressed) {
    if (!move_active_block(core::matrix::move_direction::down)) {
      core::matrix::down_freeze();
    }
  }

  if (rotate_clock_wite_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::clock_wise);
  }
  if (rotate_conter_clock_wite_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::counter_clock_wise);
  }

  if (move_bottom_pressed) {
    core::matrix::down_freeze();
  }

  if (hold_key_pressed) {
    core::matrix::hold();
  }

  if (reset_key_pressed) {
    game_play::core::matrix::init();
  }

  if (ret_pressed) {
    game_state::change_to_main_screen();
  }

  if (auto key = GetKeyPressed(); key == KEY_ESCAPE) {
    game_state::change_to_main_screen();
  }
}

} // namespace input
} // namespace game_play
} // namespace c4wt