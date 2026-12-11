#include "state_machine/game_state.h"

#include "game_play/input/input.h"
#include "game_play/render/render.h"

namespace c4wt {

namespace current_state {

static void (*fn_handle_input)() = nullptr;
static void (*fn_render)() = nullptr;

void handle_input() {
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
void init() {
  current_state::fn_handle_input = game_play::input::handle_input;
  current_state::fn_render = game_play::render::render;
}
} // namespace game_state

} // namespace c4wt