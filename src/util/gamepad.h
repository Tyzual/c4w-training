#pragma once

namespace c4wt {
namespace util {
namespace gamepad {

void update_left_stick_stat();
bool is_left_stick_move_up_once();
bool is_left_stick_move_down_once();
bool is_left_stick_move_left_once();
bool is_left_stick_move_right_once();
bool is_left_stick_move_down();
bool is_left_stick_move_left();
bool is_left_stick_move_right();
bool is_left_stick_position_center();
const char8_t* get_button_name(int button);

} // namespace gamepad
} // namespace util
} // namespace c4wt
