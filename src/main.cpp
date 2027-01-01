#include "constant/constant.h"
#include "game_play/core/playground.h"
#include "key_map/key_map.h"
#include "game_play/render/render.h"
#include "state_machine/game_state.h"

int main(void) {
  SetTraceLogLevel(LOG_NONE);
  InitWindow(c4wt::constant::SCREEN_WIDTH, c4wt::constant::SCREEN_HEIGHT,
             c4wt::constant::PROJECT_NAME);
  SetTargetFPS(c4wt::constant::FPS);
  SetExitKey(KEY_NULL);

  c4wt::game_state::init();
  c4wt::key_map::init();
  c4wt::game_play::render::init();

  // while (!WindowShouldClose()) {
  while (c4wt::game_state::running) {
    if (WindowShouldClose()) {
      break;
    }
    c4wt::current_state::handle_input();
    c4wt::current_state::render();
  }

  CloseWindow();
  return 0;
}