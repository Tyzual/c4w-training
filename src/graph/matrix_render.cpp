#include "graph/matrix_render.h"
#include "core/playground.h"

namespace c4wt {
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
      if (core::matrix::ground_[y][x].dot_) {
        Vector2 top_left{0};
        top_left.x = matrix_top_left_pixel.x + x * tile_len_pixel;
        top_left.y =
            matrix_top_left_pixel.y + to_visible_idx(y) * tile_len_pixel;
        DrawRectangle(top_left.x, top_left.y, tile_len_pixel, tile_len_pixel,
                      GRAY);
      }
    }
  }
}

template <typename BLOCK> void render_tile(const BLOCK &block) {
  const auto &shape = block.get_current_block_shape();
  for (int i = 0; i < shape.size(); ++i) {
    const auto &row = shape[i]; /* 横行*/
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].dot_) {
        auto pos_x = core::matrix::active_block_pos_x + j;
        auto pos_y = core::matrix::active_block_pos_y.to_visible_top_idx() + i;
        if (pos_x < 0 || pos_y < 0) {
          continue;
        }
        auto top_left_x_pixel =
            matrix_top_left_pixel.x + pos_x * tile_len_pixel;
        auto top_left_y_pixel =
            matrix_top_left_pixel.y + pos_y * tile_len_pixel;
        DrawRectangle(top_left_x_pixel, top_left_y_pixel, tile_len_pixel,
                      tile_len_pixel, BLACK);
      }
    }
  }
}

void render_active_block() {
#define RENDER(T)                                                              \
  if (std::holds_alternative<core::block::T>(core::matrix::active_block)) {    \
    render_tile<core::block::T>(                                               \
        std::get<core::block::T>(core::matrix::active_block));                 \
    return;                                                                    \
  }

  RENDER(i);
  RENDER(o);
  RENDER(t);
  RENDER(j);
  RENDER(l);
  RENDER(s);
  RENDER(z);

#undef RENDER
}

} // namespace render
} // namespace c4wt