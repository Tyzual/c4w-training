#include "core/playground.h"

namespace c4wt {
namespace core {
namespace matrix {
std::array<std::array<uint8_t, WIDTH>, HEIGHT> ground_{0};

std::variant<block::i, block::o, block::t, block::j, block::l, block::s,
             block::z>
    active_block;

Vector2 active_block_pos;
} // namespace matrix
} // namespace core
} // namespace c4wt
