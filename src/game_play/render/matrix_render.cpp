#include "game_play/render/matrix_render.h"

#include "game_play/core/playground.h"
#include "game_play/render/constant.h"

namespace c4wt {
namespace game_play {
namespace render {

void render_background() {
  DrawRectangleLinesEx({matrix_top_left_pixel.x, matrix_top_left_pixel.y,
                        matrix_size_pixel.x, matrix_size_pixel.y},
                       2, GRAY);
  {
    Vector2 from = matrix_top_left_pixel;
    Vector2 to = {matrix_top_left_pixel.x + matrix_size_pixel.x,
                  matrix_top_left_pixel.y};
    for (uint32_t i = 1; i < core::matrix::VISIBLE_HEIGHT; ++i) {
      from.y += tile_len_pixel;
      to.y += tile_len_pixel;
      DrawLineDashed({from.x, from.y}, {to.x, to.y}, dash_size, space_size,
                     BLACK);
    }
  }
  {
    Vector2 from = matrix_top_left_pixel;
    Vector2 to = {matrix_top_left_pixel.x,
                  matrix_top_left_pixel.y + matrix_size_pixel.y};
    for (uint32_t i = 1; i < core::matrix::WIDTH; ++i) {
      from.x += tile_len_pixel;
      to.x += tile_len_pixel;
      DrawLineDashed({from.x, from.y}, {to.x, to.y}, dash_size, space_size,
                     BLACK);
    }
  }
}

inline int32_t to_visible_idx(int32_t y) {
  return y - core::matrix::VISIBLE_HEIGHT;
}

void render_playground() {
  for (auto y = core::matrix::VISIBLE_HEIGHT; y < core::matrix::HEIGHT; ++y) {
    for (uint32_t x = 0; x < core::matrix::WIDTH; ++x) {
      if (core::matrix::ground_[y][x].state_ !=
          core::block::data::tile_state::empty) {
        Vector2 top_left{0};
        top_left.x = matrix_top_left_pixel.x + x * tile_len_pixel;
        top_left.y =
            matrix_top_left_pixel.y + to_visible_idx(y) * tile_len_pixel;
        Color color = DARKGRAY;
        if (core::matrix::ground_[y][x].state_ ==
            core::block::data::tile_state::placeholder) {
          color = LIGHTGRAY;
        }
        DrawRectangle(top_left.x, top_left.y, tile_len_pixel, tile_len_pixel,
                      color);
      }
    }
  }
}

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
template <typename BLOCK>
void render_tile(const BLOCK &block, int32_t block_pos_x,
                 const core::matrix::bottom_idx &block_pos_y, Color color) {
  for (int i = 0; i < block.size(); ++i) {
    const auto &row = block[i]; /* 横行*/
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].state_ != core::block::data::tile_state::empty) {
        auto pos_x = block_pos_x + j;
        auto pos_y = block_pos_y.to_visible_top_idx() + i;
        if (pos_x < 0 || pos_y < 0) {
          continue;
        }
        if (pos_x >= core::matrix::WIDTH ||
            pos_y >= core::matrix::VISIBLE_HEIGHT) {
          continue;
        }
        auto top_left_x_pixel =
            matrix_top_left_pixel.x + pos_x * tile_len_pixel;
        auto top_left_y_pixel =
            matrix_top_left_pixel.y + pos_y * tile_len_pixel;
        DrawRectangle(top_left_x_pixel, top_left_y_pixel, tile_len_pixel,
                      tile_len_pixel, color);
      }
    }
  }
}

void render_active_block() {

#define CASE(B_TYPE)                                                           \
  case core::block::data::block_type::B_TYPE: {                                \
    render_tile<typename core::block::to_block_data<                           \
        core::block::data::block_type::B_TYPE>::type::data_type>(              \
        core::matrix::get_active_block<                                        \
            core::block::data::block_type::B_TYPE>(),                          \
        core::matrix::active_block_pos_x, core::matrix::active_block_pos_y,    \
        BLACK);                                                                \
  } break;

  switch (core::matrix::active_block_type) {
    CASE(i);
    CASE(o);
    CASE(t);
    CASE(j);
    CASE(l);
    CASE(s);
    CASE(z);
  default: {
  } break;
  }

#undef CASE
}

void render_ghost() {
  auto ghost_pos_x = core::matrix::active_block_pos_x;
  auto ghost_pos_y = core::matrix::active_block_pos_y;
  core::matrix::get_ghost_position(ghost_pos_x, ghost_pos_y);

#define CASE(B_TYPE)                                                           \
  case core::block::data::block_type::B_TYPE: {                                \
    render_tile<typename core::block::to_block_data<                           \
        core::block::data::block_type::B_TYPE>::type::data_type>(              \
        core::matrix::get_active_block<                                        \
            core::block::data::block_type::B_TYPE>(),                          \
        ghost_pos_x, ghost_pos_y, ghost_color);                                \
  } break;

  static constexpr Color ghost_color = {0, 0, 0, 60};
  switch (core::matrix::active_block_type) {
    CASE(i);
    CASE(o);
    CASE(t);
    CASE(j);
    CASE(l);
    CASE(s);
    CASE(z);
  default: {
  } break;
  }

#undef CASE
}

} // namespace render
} // namespace game_play
} // namespace c4wt