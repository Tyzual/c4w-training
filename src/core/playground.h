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
constexpr static uint32_t WIDTH = 10;
extern std::array<std::array<uint8_t, WIDTH>, HEIGHT> ground_;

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

}; // namespace matrix
} // namespace core
} // namespace c4wt