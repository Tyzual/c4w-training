#include "state_machine/game_state.h"

#include "game_play/core/playground.h"
#include "game_play/input/input.h"
#include "game_play/render/render.h"
#include "key_config/key_config.h"
#include "main_screen/input.h"
#include "main_screen/render.h"
#include "util/gamepad.h"
#include "key_map/key_map.h"

namespace c4wt {

namespace current_state {

static void (*fn_handle_input)() = nullptr;
static void (*fn_render)() = nullptr;

void handle_input() {
  if (IsGamepadAvailable(key_map::gamepad_idx)) {
    util::gamepad::update_left_stick_stat();
  }
  if (fn_handle_input) {
    fn_handle_input();
  }
}

void render() {
  if (fn_render) {
    fn_render();
  }
}

} // namespace current_state

namespace game_state {

bool running = true;

void init() {
  current_state::fn_handle_input = main_screen::handle_input;
  current_state::fn_render = main_screen::render;
}

void change_to_game_play(game_play::core::matrix::play_mode play_mode) {
  game_play::core::matrix::init(play_mode);
  current_state::fn_handle_input = game_play::input::handle_input;
  current_state::fn_render = game_play::render::render;
}

void change_to_main_screen() {
  current_state::fn_handle_input = main_screen::handle_input;
  current_state::fn_render = main_screen::render;
}

void change_to_key_config() {
  key_config::init();
  current_state::fn_handle_input = key_config::handle_input;
  current_state::fn_render = key_config::render;
}

} // namespace game_state

} // namespace c4wt