#include "core/playground.h"

#include <stdexcept>

namespace c4wt {
namespace core {
namespace matrix {
std::array<std::array<block::data::tile, WIDTH>, HEIGHT> ground_{0};

std::variant<block::i, block::o, block::t, block::j, block::l, block::s,
             block::z>
    active_block;

// 坐标原点在左下角
uint32_t active_block_pos_x;
bottom_idx active_block_pos_y;

void add_block(char block_name) {

#define BLOCK_CASE(B_NAME)                                                     \
  case #B_NAME[0]: {                                                           \
    active_block = block::B_NAME();                                            \
    auto init_pos = get_init_position<block::B_NAME>();                        \
    active_block_pos_x = init_pos.x;                                           \
    active_block_pos_y = bottom_idx::from_top_idx(init_pos.y);                 \
  } break;

  switch (block_name) {
    BLOCK_CASE(i);
    BLOCK_CASE(o);
    BLOCK_CASE(t);
    BLOCK_CASE(j);
    BLOCK_CASE(l);
    BLOCK_CASE(s);
    BLOCK_CASE(z);
  default: {
    throw std::runtime_error("什么雷霆方块");
  } break;
  }
}

constexpr bottom_idx bottom_idx::from_top_idx(uint32_t idx_top) {
  return bottom_idx(39 - idx_top);
}

namespace test {
void fill_matrix() {
  bottom_idx b(1);
  for (int i = 0; i < 4; ++i) {
    ground_[b.to_top_idx()][i].dot_ = 1;
  }
}
} // namespace test
} // namespace matrix
} // namespace core
} // namespace c4wt
