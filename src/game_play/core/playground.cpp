#include "game_play/core/playground.h"
#include "constant/constant.h"

#include <algorithm>
#include <cstring>
#include <random>
#include <stdexcept>

namespace c4wt {
namespace game_play {
namespace core {
namespace matrix {
std::array<std::array<block::data::tile, WIDTH>, HEIGHT> ground_{};

// 坐标原点在左下角
int32_t active_block_pos_x;
bottom_idx active_block_pos_y;

block::direction active_block_direction;
block::data::block_type active_block_type;
block::data::block_type hold_block_type = block::data::block_type::MAX;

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
      if (row[j].state_ == block::data::tile_state::filled) {
        const auto pos_x = block_pos_x + j;
        const auto pos_y = block_pos_y + i;
        if (pos_x < 0) {
          return false;
        }
        if (pos_x >= core::matrix::WIDTH || pos_y >= core::matrix::HEIGHT) {
          return false;
        }
        if (pos_y > 0 &&
            ground_[pos_y][pos_x].state_ == block::data::tile_state::filled) {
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
template <typename BLOCK>
bool try_move(const BLOCK &block, move_direction d, int32_t &pos_x_after_move,
              bottom_idx &pos_y_after_move) {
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
  if (!collision_detection(block, pos_x_after_move + delta_x,
                           pos_y_after_move.to_top_idx() + delta_y)) {
    return false;
  }
  pos_x_after_move += delta_x;
  if (delta_y) {
    --pos_y_after_move;
  }
  return true;
}

bool move_active_block(move_direction direction) {

#define CASE(B_TYPE)                                                           \
  case block::data::block_type::B_TYPE: {                                      \
    return try_move(get_active_block<block::data::block_type::B_TYPE>(),       \
                    direction, active_block_pos_x, active_block_pos_y);        \
  } break;

  switch (active_block_type) {
    CASE(i);
    CASE(o);
    CASE(t);
    CASE(j);
    CASE(l);
    CASE(s);
    CASE(z);
  default: {
  } break;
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
  default: {
  } break;
  }
#undef CASE
  return false;
}

std::array<block::data::block_type, constant::CANDIDATE_BLOCK_CNT>
    candidate_block;
uint8_t active_block_idx = 0;

static std::random_device rd;

bool add_active_block() {
  add_block(candidate_block[active_block_idx]);
  ++active_block_idx;
  if (active_block_idx == constant::BLOCK_CNT) {
    std::shuffle(candidate_block.begin(),
                 candidate_block.begin() + constant::BLOCK_CNT,
                 std::mt19937(rd()));
  } else if (active_block_idx == constant::CANDIDATE_BLOCK_CNT) {
    active_block_idx = 0;
    std::shuffle(candidate_block.begin() + constant::BLOCK_CNT,
                 candidate_block.end(), std::mt19937(rd()));
  }
  for (int i = 0; i < 3; ++i) {
    move_active_block(move_direction::down);
  }

  return true;
}

namespace {
static void init_normal() {
  memset(reinterpret_cast<void *>(ground_.data()), 0, sizeof(ground_));
}

static void init_middle() {
  memset(reinterpret_cast<void *>(ground_.data()), 0, sizeof(ground_));
  for (auto i = 0z; i < ground_.size(); ++i) {
    auto &line = ground_[i];
    if (i == ground_.size() - 1) {
      for (auto i : {0, 1, 2, 3, 4, 5, 7, 8, 9}) {
        line[i] = block::data::tile{block::data::tile_state::filled, 0};
      }
    } else {
      for (auto i : {0, 1, 2, 7, 8, 9}) {
        line[i] = block::data::tile{block::data::tile_state::filled, 0};
      }
    }
  }
}
static void init_side() {
  memset(reinterpret_cast<void *>(ground_.data()), 0, sizeof(ground_));
  for (auto i = 0z; i < ground_.size(); ++i) {
    auto &line = ground_[i];
    for (auto i : {3, 4, 5, 6}) {
      line[i] = block::data::tile{block::data::tile_state::placeholder, 0};
    }
  }
}
} // namespace

static play_mode current_mode = play_mode::normal;

bool init() { return init(current_mode); }

bool init(play_mode mode) {
  current_mode = mode;
  switch (mode) {
  case play_mode::normal: {
    init_normal();
  } break;
  case play_mode::fill_middle: {
    init_middle();
  } break;
  case play_mode::fill_side: {
    init_side();
  } break;
  }
  hold_block_type = block::data::block_type::MAX;
  for (int i = 0; i < candidate_block.size(); ++i) {
    candidate_block[i] =
        static_cast<block::data::block_type>(i % constant::BLOCK_CNT);
  }
  std::shuffle(candidate_block.begin(),
               candidate_block.begin() + constant::BLOCK_CNT,
               std::mt19937(rd()));
  std::shuffle(candidate_block.begin() + constant::BLOCK_CNT,
               candidate_block.end(), std::mt19937(rd()));
  active_block_idx = 0;

  return add_active_block();
}

// BLOCK core::block::data::{t, i, o, s, z, l, j}::data_type
template <typename BLOCK> void freeze_active_block_impl(const BLOCK &block) {
  const auto active_block_pos_y_top_idx = active_block_pos_y.to_top_idx();
  for (int i = 0; i < block.size(); ++i) {
    const auto &row = block[i]; /* 横行*/
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].state_ == block::data::tile_state::filled) {
        const auto pos_x = active_block_pos_x + j;
        const auto pos_y = active_block_pos_y_top_idx + i;
        ground_[pos_y][pos_x] = row[j];
      }
    }
  }
}

void freeze_active_block() {
#define CASE(B_TYPE)                                                           \
  case block::data::block_type::B_TYPE: {                                      \
    freeze_active_block_impl(                                                  \
        get_active_block<block::data::block_type::B_TYPE>());                  \
  } break;

  switch (active_block_type) {
    CASE(i);
    CASE(o);
    CASE(t);
    CASE(j);
    CASE(l);
    CASE(s);
    CASE(z);
  default:
    break;
  }

#undef CASE
}

// 消行逻辑
// ground 左上角(0, 0)
static void clean_play_ground() {
  uint8_t clear_line_cnt = 0;
  bool current_line_cleard = true;
  for (int i = ground_.size() - 1; i >= 0; --i) {
    current_line_cleard = true;
    auto &row = ground_[i];
    for (int j = 0; j < row.size(); ++j) {
      if (row[j].state_ == block::data::tile_state::empty) {
        current_line_cleard = false;
        break;
      }
    }
    if (current_line_cleard) {
      ++clear_line_cnt;
    } else {
      if (clear_line_cnt != 0)
        ground_[i + clear_line_cnt] = ground_[i];
    }
  }

  // fill matrix in fill_middle and fill_side mode
  for (uint8_t i = 0; i < clear_line_cnt; ++i) {
    auto &line = ground_[i];
    if (current_mode == play_mode::fill_middle) {
      for (auto j : {0, 1, 2, 7, 8, 9}) {
        line[j] = block::data::tile{block::data::tile_state::filled, 0};
      }
    } else if (current_mode == play_mode::fill_side) {
      for (auto j : {3, 4, 5, 6}) {
        line[j] = block::data::tile{block::data::tile_state::placeholder, 0};
      }
    }
  }
}

void down_freeze() {
  while (move_active_block(move_direction::down)) {
    ;
  }
  freeze_active_block();
  clean_play_ground();
  core::matrix::add_active_block();
}

void get_ghost_position(int32_t &ghost_pos_x, bottom_idx &ghost_pos_y) {
#define CASE(B_TYPE)                                                           \
  case block::data::block_type::B_TYPE: {                                      \
    while (try_move(get_active_block<block::data::block_type::B_TYPE>(),       \
                    move_direction::down, ghost_pos_x, ghost_pos_y)) {         \
      ;                                                                        \
    }                                                                          \
  } break;

  switch (active_block_type) {
    CASE(i);
    CASE(o);
    CASE(t);
    CASE(j);
    CASE(l);
    CASE(s);
    CASE(z);
  default: {
  } break;
  }
#undef CASE
}

void hold() {
  auto current_hold_block_type = hold_block_type;
  hold_block_type = active_block_type;
  if (current_hold_block_type != block::data::block_type::MAX) {
    add_block(current_hold_block_type);
    for (int i = 0; i < 3; ++i) {
      move_active_block(move_direction::down);
    }
  } else {
    add_active_block();
  }
}
} // namespace matrix
} // namespace core
} // namespace game_play
} // namespace c4wt