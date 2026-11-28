#include "core/playground.h"

namespace c4wt {
namespace core {
namespace matrix {
std::array<std::array<block::data::tile, HEIGHT>, WIDTH> ground_{0};

std::variant<block::i, block::o, block::t, block::j, block::l, block::s,
             block::z>
    active_block;

// 坐标原点在左下角
uint32_t active_block_pos_x;
bottom_idx active_block_pos_y;

namespace test {
void fill_matrix() {
    bottom_idx b(1);
    for (int i = 0; i < 4; ++i) {
      ground_[i][b.to_top_idx()].dot_ = 1;
    }
}
} // namespace test
} // namespace matrix
} // namespace core
} // namespace c4wt
