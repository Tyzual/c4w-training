#include "constant/constant.h"
#include "game_play/core/playground.h"
#include "game_play/input/input.h"
#include "game_play/render/render.h"
#include "state_machine/game_state.h"

int main(void) {
  InitWindow(c4wt::constant::SCREEN_WIDTH, c4wt::constant::SCREEN_HEIGHT,
             c4wt::constant::PROJECT_NAME);
  SetTargetFPS(c4wt::constant::FPS);
  c4wt::game_state::init();
  c4wt::game_play::input::key_config::init();
  c4wt::game_play::render::init();

  c4wt::game_play::core::matrix::init();
  while (!WindowShouldClose()) {
    c4wt::current_state::handle_input();
    c4wt::current_state::render();
  }

  CloseWindow();
  return 0;
}