#pragma once

#include "constant/constant.h"
#include "core/playground.h"

namespace c4wt {
namespace render {

constexpr int32_t padding_pixel = 20;
constexpr int32_t tile_len_pixel =
    (constant::SCREEN_HEIGHT - (padding_pixel * 2)) /
    core::matrix::VISIBLE_HEIGHT;
constexpr int32_t matrix_width_pixel = tile_len_pixel * core::matrix::WIDTH;
constexpr int32_t matrix_height_pixel =
    tile_len_pixel * core::matrix::VISIBLE_HEIGHT;

constexpr int32_t dash_size = 10;
constexpr int32_t space_size = 10;

constexpr Vector2 matrix_top_left_pixel{
    constant::SCREEN_WIDTH / 2 - matrix_width_pixel / 2, padding_pixel};

constexpr Vector2 matrix_size_pixel{matrix_width_pixel, matrix_height_pixel};

void render_background();
void render_playground();
void render_active_block();
void render_ghost();

inline void render_matrix() {
  render_background();
  render_playground();
  render_active_block();
  render_ghost();
}

} // namespace render
} // namespace c4wt
