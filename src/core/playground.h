#pragma once

#include "core/block.h"
#include <array>
#include <cstdint>
#include <utility>
#include <variant>

#include "raylib.h"

namespace c4wt {
namespace core {
namespace matrix {

constexpr static uint32_t HEIGHT = 40;
constexpr static uint32_t VISIBLE_HEIGHT = 20;
constexpr static uint32_t WIDTH = 10;

// ground 中的y轴index为从上到下增长
extern std::array<std::array<block::data::tile, WIDTH>, HEIGHT> ground_;

// 游戏逻辑中坐标轴在左下角
// 渲染逻辑中坐标轴在左上角
// bottom_idx 代表这个idx从下往上增长
struct bottom_idx {
public:
  static constexpr bottom_idx from_top_idx(uint32_t idx_top);
  constexpr bottom_idx(uint32_t idx_btm = 0) : idx_btm_(idx_btm) {}

  constexpr uint32_t to_top_idx() const { return HEIGHT - 1 - idx_btm_; }

  constexpr bottom_idx &operator=(uint32_t idx_btm) {
    idx_btm = idx_btm_;
    return *this;
  }

  constexpr bottom_idx &operator--() {
    if (idx_btm_ != 0) {
      --idx_btm_;
    }
    return *this;
  }

  constexpr bottom_idx &operator++() {
    if (idx_btm_ != 0) {
      ++idx_btm_;
    }
    return *this;
  }

private:
  uint32_t idx_btm_;
};

// 俄罗斯方块场地有40格高
// 游戏中只显示下20格
// 所以y轴初始坐标为22
// （显示区域外的）左上角为（0,0）
template <typename BLOCK_TYPE> Vector2 get_init_position() {
  if constexpr (BLOCK_TYPE::DIM == 2) {
    // o block
    return Vector2(4, 16);
  } else if constexpr (BLOCK_TYPE::DIM == 3) {
    // l j s z t block
    return Vector2(3, 16);
  } else if constexpr (BLOCK_TYPE::DIM == 4) {
    // i block
    return Vector2(3, 17);
  } else {
    static_assert(false, "unsupported block dim");
  }
  std::unreachable();
}

extern std::variant<block::i, block::o, block::t, block::j, block::l, block::s,
                    block::z>
    active_block;

// 当前活动方块的坐标
extern uint32_t active_block_pos_x;
extern bottom_idx active_block_pos_y;

void add_block(char block_name);

namespace test {
void fill_matrix();
} // namespace test

}; // namespace matrix
} // namespace core
} // namespace c4wt