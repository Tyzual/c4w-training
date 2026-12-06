#include "render/render.h"

#include <array>

#include "raylib.h"
#include "render/constant.h"

namespace c4wt {
namespace render {

static std::array<RenderTexture2D,
                  static_cast<std::size_t>(core::block::data::block_type::MAX)>
    block_texture;

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
// 纹理坐标(0, 0)在左下角
// 绘制的时候要转到屏幕坐标系
template <typename BLOCK>
void render_block_to_texture(const BLOCK &block, RenderTexture2D &texture) {
  BeginTextureMode(texture);
  ClearBackground(BLANK);
  const auto tile_len_pixel = candidate_block_len_pixel / block.size();
  for (int i = 0; i < block.size(); ++i) {
    const auto &row = block[i]; /* 横行*/
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].dot_) {
        auto bottom_left_x_pixel = j * tile_len_pixel;
        auto bottom_left_y_pixel = (block.size() - 1 - i) * tile_len_pixel;
        DrawRectangle(bottom_left_x_pixel, bottom_left_y_pixel, tile_len_pixel,
                      tile_len_pixel, BLACK);
      }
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
  render_block_to_texture(core::block::data::BLOCK_TYPE::data[0],              \
                          block_texture[static_cast<size_t>(                   \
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
  constexpr Vector2 size{
      candidate_block_len_pixel + candidate_block_len_pixel_padding * 2,
      candidate_block_len_pixel + candidate_block_len_pixel_padding * 2};

  constexpr float padding_x = 20;
  constexpr float padding_y = 10;

  Vector2 top_left{matrix_top_left_pixel.x + matrix_size_pixel.x + padding_x,
                   matrix_top_left_pixel.y};

  for (uint8_t
           i = core::matrix::active_block_idx,
           end = core::matrix::active_block_idx + render_candidate_block_cnt;
       i < end; ++i) {
    DrawRectangleLinesEx({top_left.x, top_left.y, size.x, size.y}, 2, GRAY);
    auto block =
        core::matrix::candidate_block[i < constant::CANDIDATE_BLOCK_CNT
                                          ? i
                                          : i - constant::CANDIDATE_BLOCK_CNT];
    DrawTextureEx(block_texture[static_cast<size_t>(block)].texture,
                  {top_left.x + candidate_block_len_pixel_padding,
                   top_left.y + candidate_block_len_pixel_padding},
                  0, -1, WHITE);
    // const auto &texture = block_texture[static_cast<size_t>(block)].texture;
    // Rectangle src = {0.0f, 0.0f, static_cast<float>(texture.width),
    //                  static_cast<float>(texture.height)};
    // Rectangle dst = {top_left.x + candidate_block_len_pixel_padding,
    //                  top_left.y + candidate_block_len_pixel_padding,
    //                  static_cast<float>(-texture.width),
    //                  static_cast<float>(texture.height)};
    // Vector2 origin = {0.0f, 0.0f};
    // DrawTexturePro(texture, src, dst, origin, 0, WHITE);
    top_left.y += size.y + padding_y;
  }
}

} // namespace render
} // namespace c4wt
