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
extern std::array<std::array<block::data::tile, HEIGHT>, WIDTH> ground_;

// 游戏逻辑中坐标轴在左下角
// 渲染逻辑中坐标轴在左上角
// bottom_idx 代表这个idx从下往上增长
struct bottom_idx {
public:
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

// top left is (0, 0)
template <typename BLOCK_TYPE>
Vector2 get_init_position(const BLOCK_TYPE &block) {
  if constexpr (BLOCK_TYPE::DIM == 2 || BLOCK_TYPE::DIM == 3) {
    return Vector2(4, 22);
  } else if constexpr (BLOCK_TYPE::DIM == 4) {
    return Vector2(3, 22);
  } else {
    static_assert(false, "unsupported block dim");
  }
  std::unreachable();
}

extern std::variant<block::i, block::o, block::t, block::j, block::l, block::s,
                    block::z>
    active_block;
extern Vector2 active_block_pos;

template <typename BLOCK_TYPE> void add_block(const BLOCK_TYPE &block) {
  active_block = block;
  active_block_pos = get_init_position(block);
}

namespace test {
void fill_matrix();
} // namespace test

}; // namespace matrix
} // namespace core
} // namespace c4wt