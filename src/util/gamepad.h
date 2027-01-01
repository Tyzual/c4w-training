#pragma once

namespace c4wt {
namespace util {
namespace gamepad {

void update_left_stick_stat();
bool is_left_stick_move_down_once();
bool is_left_stick_move_up_once();
bool is_left_stick_move_left_once();
bool is_left_stick_move_right_once();
const char8_t* get_button_name(int button);

} // namespace gamepad
} // namespace util
} // namespace c4wt
