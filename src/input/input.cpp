#include "input/input.h"

#include "core/playground.h"

#include "raylib.h"

namespace c4wt {
namespace input {

static float key_pressed_duration = 0;

// seconds
constexpr float MOVE_THRSHOLD = 0.1;
constexpr float FIST_LOCK_THRESHOLD = 0.3;
float move_threshold = FIST_LOCK_THRESHOLD;

static bool first_locked = false;

void handle_input() {
  const bool is_left_key_pressed = IsKeyPressed(KEY_A);
  const bool is_right_key_pressed = IsKeyPressed(KEY_D);
  const bool is_left_key_down = IsKeyDown(KEY_A);
  const bool is_right_key_down = IsKeyDown(KEY_D);

  const bool is_left_key_released = IsKeyReleased(KEY_A);
  const bool is_right_key_released = IsKeyReleased(KEY_D);

  if (is_left_key_released || is_right_key_released) {
    key_pressed_duration = 0;
    first_locked = false;
    move_threshold = FIST_LOCK_THRESHOLD;
  }

  if (is_left_key_down || is_right_key_down) {
    key_pressed_duration += GetFrameTime();

    if (key_pressed_duration >= move_threshold) {
      key_pressed_duration -= move_threshold;
      if (!first_locked) {
        move_threshold = MOVE_THRSHOLD;
        first_locked = true;
      }
      if (is_left_key_down) {
        --core::matrix::active_block_pos_x;
      } else if (is_right_key_down) {
        ++core::matrix::active_block_pos_x;
      }
    }
  }

  if (is_left_key_pressed) {
    --core::matrix::active_block_pos_x;
  }

  if (is_right_key_pressed) {
    ++core::matrix::active_block_pos_x;
  }
}
} // namespace input
} // namespace c4wt
