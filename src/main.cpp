#include "constant/constant.h"
#include "core/block.h"
#include "core/playground.h"
#include "graph/render.h"

#define CHECK_PRINT(x)                                                         \
  printf("block dim:%u\n", x.DIM);                                             \
  for (int i = 0; i < 4; ++i) {                                                \
    x.print();                                                                 \
    x.rotate(c4wt::core::block::direction::clock_wise);                        \
  }                                                                            \
  for (int i = 0; i < 4; ++i) {                                                \
    x.print();                                                                 \
    x.rotate(c4wt::core::block::direction::counter_clock_wise);                \
  }

static void _test() {
  c4wt::core::block::i i_;
  CHECK_PRINT(i_);
  c4wt::core::matrix::get_init_position(i_);
  c4wt::core::block::o o_;
  CHECK_PRINT(o_);
  c4wt::core::matrix::get_init_position(o_);
  c4wt::core::block::j j_;
  CHECK_PRINT(j_);
  c4wt::core::matrix::get_init_position(j_);
  c4wt::core::block::l l_;
  CHECK_PRINT(l_);
  c4wt::core::matrix::get_init_position(l_);
  c4wt::core::block::t t_;
  CHECK_PRINT(t_);
  c4wt::core::matrix::get_init_position(t_);
  c4wt::core::block::s s_;
  CHECK_PRINT(s_);
  c4wt::core::matrix::get_init_position(s_);
  c4wt::core::block::z z_;
  CHECK_PRINT(z_);
  c4wt::core::matrix::get_init_position(z_);
  c4wt::core::matrix::add_block(z_);
}

int main(void) {
  InitWindow(c4wt::constant::SCREEN_WIDTH, c4wt::constant::SCREEN_HEIGHT,
             c4wt::constant::PROJECT_NAME);
  SetTargetFPS(c4wt::constant::FPS);
  c4wt::core::matrix::test::fill_matrix();

  while (!WindowShouldClose()) {
    c4wt::render::render();
  }

  CloseWindow();
  return 0;
}