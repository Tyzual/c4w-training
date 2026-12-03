#include "core/playground.h"

#include <stdexcept>

namespace c4wt {
namespace core {
namespace matrix {
std::array<std::array<block::data::tile, WIDTH>, HEIGHT> ground_{0};

// 坐标原点在左下角
int32_t active_block_pos_x;
bottom_idx active_block_pos_y;

block::direction active_block_direction;
block::data::block_type active_block_type;

void add_block(block::data::block_type block_type) {

  active_block_type = block_type;
  active_block_direction.reset();

#define BLOCK_CASE(B_TYPE)                                                     \
  case block::data::block_type::B_TYPE: {                                      \
    auto init_pos = get_init_position<                                         \
        block::to_block_data<block::data::block_type::B_TYPE>::type>();        \
    active_block_pos_x = init_pos.x;                                           \
    active_block_pos_y = bottom_idx::from_top_idx(init_pos.y);                 \
  } break;

  switch (block_type) {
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
#undef BLOCK_CASE
}

constexpr bottom_idx bottom_idx::from_top_idx(int32_t idx_top) {
  return bottom_idx(39 - idx_top);
}

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
// ground 左上角为(0, 0), visible 左上角为(20, 0)
// 右为X轴正方向，下为Y轴正方向
template <typename BLOCK>
bool collision_detection(const BLOCK &block, int block_pos_x, int block_pos_y) {
  for (int i = 0; i < block.size(); ++i) {
    const auto &row = block[i]; /* 横行*/
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].dot_) {
        const auto pos_x = block_pos_x + j;
        const auto pos_y = block_pos_y + i;
        if (pos_x < 0) {
          return false;
        }
        if (pos_x >= core::matrix::WIDTH || pos_y >= core::matrix::HEIGHT) {
          return false;
        }
        if (pos_y > 0 && ground_[pos_y][pos_x].dot_) {
          return false;
        }
      }
    }
  }
  return true;
}

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
// ground 左上角为(0, 0), visible 左上角为(20, 0)
// 右为X轴正方向，下为Y轴正方向
template <typename BLOCK> bool try_move(const BLOCK &block, move_direction d) {
  int delta_x = 0;
  int delta_y = 0;
  switch (d) {
  case move_direction::left: {
    delta_x = -1;
  } break;
  case move_direction::right: {
    delta_x = 1;
  } break;
  case move_direction::down: {
    delta_y = 1;
  }
  default:
    break;
  }
  if (!collision_detection(block, active_block_pos_x + delta_x,
                           active_block_pos_y.to_top_idx() + delta_y)) {
    return false;
  }
  active_block_pos_x += delta_x;
  if (delta_y) {
    --active_block_pos_y;
  }
  return true;
}

bool move_active_block(move_direction direction) {

#define CASE(B_TYPE)                                                           \
  case block::data::block_type::B_TYPE: {                                      \
    return try_move(get_active_block<core::block::data::block_type::B_TYPE>(), \
                    direction);                                                \
  } break;

  switch (active_block_type) {
    CASE(i);
    CASE(o);
    CASE(t);
    CASE(j);
    CASE(l);
    CASE(s);
    CASE(z);
  }
#undef CASE

  return false;
}

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
// BLOCK 为旋转之后的形状
template <typename BLOCK, int wall_kick_map_idx>
bool try_rotate(const BLOCK &block, const block::direction &from,
                const block::direction &to) {
  // const auto &candidate_position =
  //     block::wall_kick_map<wall_kick_map_idx>::map[std::make_pair(from, to)];
  if (const auto it = block::wall_kick_map<wall_kick_map_idx>::map.find(
          std::make_pair(from, to));
      it != block::wall_kick_map<wall_kick_map_idx>::map.end()) {

    // it->second
    // 右为x轴正方向
    // 上为y轴正方向
    // ground 左上角为(0, 0), visible 左上角为(20, 0)
    // 右为X轴正方向，下为Y轴正方向
    for (const auto &candidate_position : it->second) {
      const auto pos_x = active_block_pos_x + candidate_position.first;
      const auto pos_y =
          active_block_pos_y.to_top_idx() - candidate_position.second;
      if (collision_detection(block, pos_x, pos_y)) {
        active_block_pos_x = pos_x;
        active_block_pos_y.set_top_idx(pos_y);
        active_block_direction = to;
        return true;
      }
    }
  }
  return false;
}

bool rotate_active_block(block::direction::rotate_direction d) {
  auto target_direction = active_block_direction;
  target_direction.rotate(d);

#define CASE(B_TYPE)                                                           \
  case block::data::block_type::B_TYPE: {                                      \
    return try_rotate<typename block::to_block_data<                           \
                          block::data::block_type::B_TYPE>::type::data_type,   \
                      block::to_block_data<block::data::block_type::B_TYPE>::  \
                          type::WALL_KICK_TABLE_IDX>(                          \
        block::to_block_data<                                                  \
            block::data::block_type::B_TYPE>::type::data[target_direction],    \
        active_block_direction, target_direction);                             \
  }

  switch (active_block_type) {
    CASE(i);
    CASE(t);
    CASE(s);
    CASE(z);
    CASE(l);
    CASE(j);
    // o 不能旋转
  }
#undef CASE
  return false;
}

namespace test {
void fill_matrix() {
  {
    bottom_idx b(1);
    for (int i = 0; i < 4; ++i) {
      ground_[b.to_top_idx()][i].dot_ = 1;
    }
  }

  {
    bottom_idx b(19);
    for (int i = 0; i < 2; ++i) {
      ground_[b.to_top_idx()][i].dot_ = 1;
    }
  }
  {
    bottom_idx b(19);
    for (int i = 0; i < 2; ++i) {
      ground_[b.to_top_idx()][i + 8].dot_ = 1;
    }
  }
}
} // namespace test
} // namespace matrix
} // namespace core
} // namespace c4wt
