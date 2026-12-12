#include "main_screen/input.h"

#include "main_screen/render.h"
#include "state_machine/game_state.h"

#include "raylib.h"

namespace c4wt {
namespace main_screen {

void handle_input() {
  const bool left_btn_release = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
  if (left_btn_release) {
    auto pos = GetMousePosition();
    if (CheckCollisionPointRec(pos, start_btn_rect)) {
      game_state::change_to_game_play();
    }
  }
}

} // namespace main_screen
} // namespace c4wt