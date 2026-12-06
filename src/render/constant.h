#pragma once

#include <cstdint>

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

constexpr int32_t candidate_block_len_pixel =
    static_cast<float>(tile_len_pixel) * 2.5f;
constexpr int32_t candidate_block_len_pixel_padding = 5;

constexpr uint8_t render_candidate_block_cnt = 6;

constexpr Vector2 matrix_top_left_pixel{
    constant::SCREEN_WIDTH / 2 - matrix_width_pixel / 2, padding_pixel};

constexpr Vector2 matrix_size_pixel{matrix_width_pixel, matrix_height_pixel};

} // namespace render
} // namespace c4wt