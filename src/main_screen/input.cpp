#include "main_screen/input.h"

#include "main_screen/render.h"
#include "state_machine/game_state.h"

#include "raylib.h"

namespace c4wt {
namespace main_screen {

void handle_input() {
  const bool left_btn_release = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
  const auto &render_data = get_data();
  auto pos = GetMousePosition();
  for (auto i = 0z; i < render_data.size(); ++i) {
    const auto &item = render_data[i];
    if (CheckCollisionPointRec(pos, item.rect)) {
      active_button = i;
      if (left_btn_release) {
        if (i >= static_cast<size_t>(button_idx::exercise_normal) &&
            i <= static_cast<size_t>(button_idx::play_side)) {
          auto play_mode = game_play::core::matrix::play_mode::normal;
          if (i == static_cast<size_t>(button_idx::play_side)) {
            play_mode = game_play::core::matrix::play_mode::fill_side;
          } else if (i == static_cast<size_t>(button_idx::play_middle)) {
            play_mode = game_play::core::matrix::play_mode::fill_middle;
          }
          game_state::change_to_game_play(play_mode);
        } else {
          if (i == static_cast<size_t>(button_idx::key_config)) {
            game_state::change_to_key_config();
          }
        }
      }
    }
  }

  if (auto key = GetKeyPressed(); key == KEY_ESCAPE) {
    game_state::running = false;
  }
}

} // namespace main_screen
} // namespace c4wt