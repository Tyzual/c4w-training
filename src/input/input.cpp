#include "input/input.h"

#include "core/playground.h"

#include "raylib.h"

namespace c4wt {
namespace input {

static float key_pressed_duration = 0;

// seconds
constexpr float MOVE_THRSHOLD = 0.05;
constexpr float FIST_LOCK_THRESHOLD = 0.15;
static float move_threshold = FIST_LOCK_THRESHOLD;

static bool first_locked = false;

void handle_input() {
  const bool is_left_key_pressed = IsKeyPressed(KEY_A);
  const bool is_right_key_pressed = IsKeyPressed(KEY_D);
  const bool is_j_key_pressed = IsKeyPressed(KEY_J);
  const bool is_k_key_pressed = IsKeyPressed(KEY_K);
  const bool is_s_key_pressed = IsKeyPressed(KEY_S);
  const bool is_l_key_pressed = IsKeyPressed(KEY_L);
  const bool is_space_pressed = IsKeyPressed(KEY_SPACE);
  const bool is_left_key_down = IsKeyDown(KEY_A);
  const bool is_right_key_down = IsKeyDown(KEY_D);
  const bool is_s_key_down = IsKeyDown(KEY_S);

  const bool is_left_key_released = IsKeyReleased(KEY_A);
  const bool is_right_key_released = IsKeyReleased(KEY_D);
  const bool is_s_key_released = IsKeyReleased(KEY_S);

  if (is_left_key_released || is_right_key_released || is_s_key_released) {
    key_pressed_duration = 0;
    first_locked = false;
    move_threshold = FIST_LOCK_THRESHOLD;
  }

  if (is_left_key_down || is_right_key_down || is_s_key_down) {
    key_pressed_duration += GetFrameTime();

    if (key_pressed_duration >= move_threshold) {
      key_pressed_duration -= move_threshold;
      if (!first_locked) {
        move_threshold = MOVE_THRSHOLD;
        first_locked = true;
      }
      if (is_left_key_down) {
        move_active_block(core::matrix::move_direction::left);
      } else if (is_right_key_down) {
        move_active_block(core::matrix::move_direction::right);
      } else if (is_s_key_down) {
        move_active_block(core::matrix::move_direction::down);
      }
    }
  }

  if (is_left_key_pressed) {
    move_active_block(core::matrix::move_direction::left);
  }

  if (is_right_key_pressed) {
    move_active_block(core::matrix::move_direction::right);
  }

  if (is_s_key_pressed) {
    if (!move_active_block(core::matrix::move_direction::down)) {
      core::matrix::down_freeze();
    }
  }

  if (is_j_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::clock_wise);
  }
  if (is_k_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::counter_clock_wise);
  }

  if (is_space_pressed) {
    core::matrix::down_freeze();
  }

  if (is_l_key_pressed) {
    core::matrix::hold();
  }
}
} // namespace input
} // namespace c4wt
