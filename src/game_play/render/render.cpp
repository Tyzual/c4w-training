#include "game_play/render/render.h"

#include <array>

#include "raylib.h"

#include "game_play/render/constant.h"

namespace c4wt {
namespace game_play {
namespace render {

static std::array<RenderTexture2D,
                  static_cast<std::size_t>(core::block::data::block_type::MAX)>
    block_texture;

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
// 纹理坐标(0, 0)在左下角
// 绘制的时候要转到屏幕坐标系
template <typename BLOCK, int block_dim>
void render_block_to_texture(const BLOCK &block, RenderTexture2D &texture) {
  BeginTextureMode(texture);
  ClearBackground(BLANK);

  constexpr uint32_t render_line_offset = (block_dim == 3 ? 2 : 3);
  const auto tile_len_pixel = candidate_block_len_pixel / 4;
  for (int i = 0; i < block.size(); ++i) {
    const auto &row = block[i]; /* 横行*/
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].state_ != core::block::data::tile_state::empty) {
        auto bottom_left_x_pixel = j * tile_len_pixel;
        auto bottom_left_y_pixel = (render_line_offset - i) * tile_len_pixel;
        DrawRectangle(bottom_left_x_pixel, bottom_left_y_pixel, tile_len_pixel,
                      tile_len_pixel, BLACK);
      }
    }
  }
  EndTextureMode();
}

template <>
void render_block_to_texture<core::block::data::o::data_type, 2>(
    const core::block::data::o::data_type &block, RenderTexture2D &texture) {
  BeginTextureMode(texture);
  ClearBackground(BLANK);
  const auto tile_len_pixel = candidate_block_len_pixel / 4;
  for (int i = 1; i < 3; ++i) { // i 横行
    for (int j = 0; j < 2; ++j) {
      auto bottom_left_x_pixel = j * tile_len_pixel;
      auto bottom_left_y_pixel = i * tile_len_pixel;
      DrawRectangle(bottom_left_x_pixel, bottom_left_y_pixel, tile_len_pixel,
                    tile_len_pixel, BLACK);
    }
  }
  EndTextureMode();
}

void init() {
  for (auto &texture : block_texture) {
    texture =
        LoadRenderTexture(candidate_block_len_pixel, candidate_block_len_pixel);
  }
#define RENDER_TEXTURE(BLOCK_TYPE)                                             \
  render_block_to_texture<core::block::data::BLOCK_TYPE::data_type,            \
                          core::block::data::BLOCK_TYPE::DIM>(                 \
      core::block::data::BLOCK_TYPE::data[0],                                  \
      block_texture[static_cast<size_t>(                                       \
          core::block::data::block_type::BLOCK_TYPE)]);

  RENDER_TEXTURE(l);
  RENDER_TEXTURE(j);
  RENDER_TEXTURE(s);
  RENDER_TEXTURE(z);
  RENDER_TEXTURE(i);
  RENDER_TEXTURE(o);
  RENDER_TEXTURE(t);

#undef RENDER_TEXTURE
}

void render_candidate_block() {
  constexpr Vector2 size{candidate_block_len_pixel, candidate_block_len_pixel};

  constexpr float padding_x = 20;
  constexpr float padding_y = 20;
  constexpr int font_size = 40;

  DrawText("Next", matrix_top_left_pixel.x + matrix_size_pixel.x + padding_x,
           matrix_top_left_pixel.y, font_size, BLACK);
  Vector2 top_left{matrix_top_left_pixel.x + matrix_size_pixel.x + padding_x,
                   matrix_top_left_pixel.y + padding_y};

  for (uint8_t
           i = core::matrix::active_block_idx,
           end = core::matrix::active_block_idx + render_candidate_block_cnt;
       i < end; ++i) {
    const float scale = ((i == core::matrix::active_block_idx) ? 1.5 : 1);
    auto block =
        core::matrix::candidate_block[i < constant::CANDIDATE_BLOCK_CNT
                                          ? i
                                          : i - constant::CANDIDATE_BLOCK_CNT];
    DrawTextureEx(block_texture[static_cast<size_t>(block)].texture,
                  {top_left.x, top_left.y}, 0, scale, WHITE);
    top_left.y +=
        ((i == core::matrix::active_block_idx) ? size.y * 1.5 : size.y);
  }
}

void render_hold_block() {

  constexpr float padding_x = -200;
  constexpr float padding_y = 30;
  const auto pos_x = matrix_top_left_pixel.x + padding_x;
  const auto pos_y = matrix_top_left_pixel.y + padding_y;
  DrawText("Hold", matrix_top_left_pixel.x + padding_x, matrix_top_left_pixel.y,
           40, BLACK);
  if (core::matrix::hold_block_type != core::block::data::block_type::MAX) {
    DrawTextureEx(
        block_texture[static_cast<size_t>(core::matrix::hold_block_type)]
            .texture,
        {pos_x, pos_y}, 0, 1.5, WHITE);
  }
}

} // namespace render
} // namespace game_play
} // namespace c4wt