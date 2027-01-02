#include "game_play/input/input.h"

#include "game_play/core/playground.h"
#include "key_map/key_map.h"
#include "state_machine/game_state.h"
#include "util/gamepad.h"

#include "raylib.h"

#include <filesystem>
#include <fstream>

namespace c4wt {
namespace game_play {
namespace input {

static float key_pressed_duration = 0;
static float stick_push_duration = 0;

// seconds
constexpr float KEY_MOVE_THRSHOLD = 0.05;
constexpr float KEY_FIRST_LOCK_THRESHOLD = 0.20;
static float key_move_threshold = KEY_FIRST_LOCK_THRESHOLD;
static bool key_first_locked = false;

constexpr float STICK_MOVE_THRSHOLD = 0.05;
constexpr float STICK_FIRST_LOCK_THRESHOLD = 0.1;
static float stick_move_threshold = STICK_FIRST_LOCK_THRESHOLD;
static bool stick_first_locked = false;

static void handle_keyboard() {
  const bool left_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_left)]);
  const bool right_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_right)]);
  const bool rotate_clock_wise_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::rotate_clock_wise)]);
  const bool rotate_conter_clock_wise_key_pressed =
      IsKeyPressed(key_map::keyboard[static_cast<uint8_t>(
          key_map::key::rotate_counter_clock_wise)]);
  const bool reset_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::reset)]);
  const bool move_down_key_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_down)]);
  const bool hold_key_pressed =
      IsKeyPressed(key_map::keyboard[static_cast<uint8_t>(key_map::key::hold)]);
  const bool move_bottom_pressed = IsKeyPressed(
      key_map::keyboard[static_cast<uint8_t>(key_map::key::move_bottom)]);
  const bool ret_pressed =
      IsKeyPressed(key_map::keyboard[static_cast<uint8_t>(key_map::key::ret)]);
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
    key_first_locked = false;
    key_move_threshold = KEY_FIRST_LOCK_THRESHOLD;
  }

  if (left_key_down || right_key_down || move_down_key_down) {
    key_pressed_duration += GetFrameTime();

    if (key_pressed_duration >= key_move_threshold) {
      key_pressed_duration -= key_move_threshold;
      if (!key_first_locked) {
        key_move_threshold = KEY_MOVE_THRSHOLD;
        key_first_locked = true;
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

  if (rotate_clock_wise_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::clock_wise);
  }
  if (rotate_conter_clock_wise_key_pressed) {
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

static void handle_gamepad() {
  const bool start_move_left = util::gamepad::is_left_stick_move_left_once();
  const bool start_move_right = util::gamepad::is_left_stick_move_right_once();
  const bool rotate_clock_wise = IsGamepadButtonPressed(
      key_map::gamepad_idx, key_map::gamepad_map[static_cast<uint8_t>(
                                key_map::gamepad::rotate_clock_wise)]);
  const bool rotate_counter_clock_wise = IsGamepadButtonPressed(
      key_map::gamepad_idx, key_map::gamepad_map[static_cast<uint8_t>(
                                key_map::gamepad::rotate_counter_clock_wise)]);
  const bool reset = IsGamepadButtonPressed(
      key_map::gamepad_idx,
      key_map::gamepad_map[static_cast<uint8_t>(key_map::gamepad::reset)]);
  const bool hold = IsGamepadButtonPressed(
      key_map::gamepad_idx,
      key_map::gamepad_map[static_cast<uint8_t>(key_map::gamepad::hold)]);
  const bool move_bottom = IsGamepadButtonPressed(
      key_map::gamepad_idx, key_map::gamepad_map[static_cast<uint8_t>(
                                key_map::gamepad::move_bottom)]);
  const bool ret = IsGamepadButtonPressed(key_map::gamepad_idx,
                                          GAMEPAD_BUTTON_RIGHT_FACE_RIGHT);
  const bool start_move_down = util::gamepad::is_left_stick_move_down_once();
  const bool move_left = util::gamepad::is_left_stick_move_left();
  const bool move_right = util::gamepad::is_left_stick_move_right();
  const bool move_down = util::gamepad::is_left_stick_move_down();
  const bool left_stick_released =
      util::gamepad::is_left_stick_position_center();
  if (left_stick_released) {
    stick_push_duration = 0;
    stick_first_locked = false;
    stick_move_threshold = STICK_FIRST_LOCK_THRESHOLD;
  }

  if (move_left || move_right || move_down) {
    stick_push_duration += GetFrameTime();

    if (stick_push_duration >= stick_move_threshold) {
      stick_push_duration -= stick_move_threshold;
      if (!stick_first_locked) {
        stick_move_threshold = STICK_MOVE_THRSHOLD;
        stick_first_locked = true;
      }
      if (move_left) {
        move_active_block(core::matrix::move_direction::left);
      } else if (move_right) {
        move_active_block(core::matrix::move_direction::right);
      } else if (move_down) {
        move_active_block(core::matrix::move_direction::down);
      }
    }
  }
  if (start_move_left) {
    move_active_block(core::matrix::move_direction::left);
  }
  if (start_move_right) {
    move_active_block(core::matrix::move_direction::right);
  }
  if (start_move_down) {
    if (!move_active_block(core::matrix::move_direction::down)) {
      core::matrix::down_freeze();
    }
  }
  if (rotate_clock_wise) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::clock_wise);
  }
  if (rotate_counter_clock_wise) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::counter_clock_wise);
  }
  if (move_bottom) {
    core::matrix::down_freeze();
  }
  if (hold) {
    core::matrix::hold();
  }
  if (reset) {
    game_play::core::matrix::init();
  }
  if (ret) {
    game_state::change_to_main_screen();
  }
}

void handle_input() {
  handle_keyboard();
  handle_gamepad();
}

} // namespace input
} // namespace game_play
} // namespace c4wt