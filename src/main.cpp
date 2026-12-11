#include "constant/constant.h"
#include "core/block.h"
#include "core/playground.h"
#include "input/input.h"
#include "render/render.h"

int main(void) {
  InitWindow(c4wt::constant::SCREEN_WIDTH, c4wt::constant::SCREEN_HEIGHT,
             c4wt::constant::PROJECT_NAME);
  SetTargetFPS(c4wt::constant::FPS);
  c4wt::input::key_config::init();
  c4wt::core::matrix::init();
  c4wt::render::init();
  while (!WindowShouldClose()) {
    c4wt::input::handle_input();
    c4wt::render::render();
  }

  CloseWindow();
  return 0;
}