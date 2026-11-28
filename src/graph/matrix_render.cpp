#include "graph/matrix_render.h"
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

inline uint32_t to_visible_idx(uint32_t y) {
  return y - core::matrix::VISIBLE_HEIGHT;
}


void render_playground() {
  for (auto y = core::matrix::VISIBLE_HEIGHT; y < core::matrix::HEIGHT; ++y) {
    for (uint32_t x = 0; x < core::matrix::WIDTH; ++x) {
      if (core::matrix::ground_[y][x].dot_) {
        Vector2 top_left{0};
        top_left.x = matrix_top_left_pixel.x + x * tile_len_pixel;
        top_left.y = matrix_top_left_pixel.y + to_visible_idx(y) * tile_len_pixel;
        DrawRectangle(top_left.x, top_left.y, tile_len_pixel, tile_len_pixel, BLACK);
      }
    }
  }
}

} // namespace render
} // namespace c4wt