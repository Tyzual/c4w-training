#include "constant/constant.h"
#include "core/block.h"
#include "core/playground.h"
#include "graph/render.h"
#include "input/input.h"

int main(void) {
  InitWindow(c4wt::constant::SCREEN_WIDTH, c4wt::constant::SCREEN_HEIGHT,
             c4wt::constant::PROJECT_NAME);
  SetTargetFPS(c4wt::constant::FPS);
  // c4wt::core::matrix::test::fill_matrix();

  // static constexpr c4wt::core::block::data::block_type block_list[] = {
  //     c4wt::core::block::data::block_type::i,
  //     c4wt::core::block::data::block_type::o,
  //     c4wt::core::block::data::block_type::t,
  //     c4wt::core::block::data::block_type::s,
  //     c4wt::core::block::data::block_type::z,
  //     c4wt::core::block::data::block_type::j,
  //     c4wt::core::block::data::block_type::l,
  // };
  // static constexpr int block_list_size =
  //     sizeof(block_list) / sizeof(block_list[0]);
  // uint32_t counter = 0;
  // uint32_t idx = 0;
  // uint32_t direct = 0;

  // auto add_shape = [&] {
  //   c4wt::core::matrix::add_block(block_list[idx]);
  //   for (int i = 0; i < 3; ++i) {
  //     c4wt::core::matrix::move_active_block(
  //         c4wt::core::matrix::move_direction::down);
  //   }
  // };
  // add_shape();
  c4wt::core::matrix::init();
  while (!WindowShouldClose()) {
    c4wt::input::handle_input();
    // ++counter;
    // if (counter >= 2 * c4wt::constant::FPS) {
    //   ++direct;
    //   if (direct >= 4) {
    //     ++idx;
    //     if (idx >= block_list_size) {
    //       idx = 0;
    //     }
    //     direct = 0;
    //     add_shape();
    //   } else {
    //     c4wt::core::matrix::rotate_active_block(
    //         c4wt::core::block::direction::rotate_direction::counter_clock_wise);
    //   }
    //   counter = 0;
    // }
    c4wt::render::render();
  }

  CloseWindow();
  return 0;
}