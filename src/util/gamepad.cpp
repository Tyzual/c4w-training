#include "util/gamepad.h"

#include "raylib.h"

#include "constant/constant.h"
#include "key_map/key_map.h"

namespace c4wt {
namespace util {
namespace gamepad {

static bool move_down_triggered = false;
static bool move_up_triggered = false;
static bool move_left_triggered = false;
static bool move_right_triggered = false;

static float stick_x = 0;
static float stick_y = 0;

void update_left_stick_stat() {
  stick_x = GetGamepadAxisMovement(key_map::gamepad_idx, GAMEPAD_AXIS_LEFT_X);
  stick_y = GetGamepadAxisMovement(key_map::gamepad_idx, GAMEPAD_AXIS_LEFT_Y);

  auto handle_dead_zone = [](float &stick) {
    if (stick > -constant::STICK_DEAD_ZONE &&
        stick < constant::STICK_DEAD_ZONE) {
      stick = 0.0f;
    }
  };
  handle_dead_zone(stick_x);
  handle_dead_zone(stick_y);
  if (stick_x == 0) {
    move_left_triggered = false;
    move_right_triggered = false;
  }
  if (stick_y == 0) {
    move_up_triggered = false;
    move_down_triggered = false;
  }
}

bool is_left_stick_move_up_once() {
  if (stick_y < 0.0f && !move_up_triggered) {
    move_up_triggered = true;
    return true;
  }
  return false;
}

bool is_left_stick_move_down_once() {
  if (stick_y > 0.0f && !move_down_triggered) {
    move_down_triggered = true;
    return true;
  }
  return false;
}

bool is_left_stick_move_left_once() {
  if (stick_x < 0.0f && !move_left_triggered) {
    move_left_triggered = true;
    return true;
  }
  return false;
}

bool is_left_stick_move_right_once() {
  if (stick_x > 0.0f && !move_right_triggered) {
    move_right_triggered = true;
    return true;
  }
  return false;
}

bool is_left_stick_move_down() { return stick_y > 0.0f; }

bool is_left_stick_move_left() { return stick_x < 0.0f; }

bool is_left_stick_move_right() { return stick_x > 0.0f; }

bool is_left_stick_position_center() {
  return stick_x == 0.0f && stick_y == 0.0f;
}

const char8_t *get_button_name(int button) {
  switch (button) {
  case GAMEPAD_BUTTON_RIGHT_FACE_RIGHT:
    return u8"B";
  case GAMEPAD_BUTTON_RIGHT_FACE_LEFT:
    return u8"X";
  case GAMEPAD_BUTTON_RIGHT_FACE_UP:
    return u8"Y";
  case GAMEPAD_BUTTON_RIGHT_FACE_DOWN:
    return u8"X";
  case GAMEPAD_BUTTON_LEFT_TRIGGER_1:
    return u8"LB";
  case GAMEPAD_BUTTON_LEFT_TRIGGER_2:
    return u8"LT";
  case GAMEPAD_BUTTON_RIGHT_TRIGGER_1:
    return u8"RB";
  case GAMEPAD_BUTTON_RIGHT_TRIGGER_2:
    return u8"RT";
  default:
    return u8"unknown";
  }
}

} // namespace gamepad
} // namespace util
} // namespace c4wt