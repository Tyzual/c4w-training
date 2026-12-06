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

} // namespace render
} // namespace c4wt