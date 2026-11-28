#include "constant/constant.h"
#include "core/block.h"
#include "core/playground.h"
#include "graph/render.h"

int main(void) {
  InitWindow(c4wt::constant::SCREEN_WIDTH, c4wt::constant::SCREEN_HEIGHT,
             c4wt::constant::PROJECT_NAME);
  SetTargetFPS(c4wt::constant::FPS);
  c4wt::core::matrix::test::fill_matrix();
  c4wt::core::matrix::add_block('z');

  while (!WindowShouldClose()) {
    c4wt::render::render();
  }

  CloseWindow();
  return 0;
}