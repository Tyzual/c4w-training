#pragma once

#include <array>
#include <cstdint>

#include "constant/constant.h"
#include "game_play/core/block.h"

#include "raylib.h"

namespace c4wt {
namespace game_play {
namespace core {
namespace matrix {

constexpr static int32_t HEIGHT = 40;
constexpr static int32_t VISIBLE_HEIGHT = 20;
constexpr static int32_t WIDTH = 10;

// ground 中的y轴index为从上到下增长
extern std::array<std::array<block::data::tile, WIDTH>, HEIGHT> ground_;

// 游戏逻辑中坐标轴在左下角
// 渲染逻辑中坐标轴在左上角
// bottom_idx 代表这个idx从下往上增长
struct bottom_idx {
public:
  static constexpr bottom_idx from_top_idx(int32_t idx_top);
  constexpr bottom_idx(int32_t idx_btm = 0) : idx_btm_(idx_btm) {}

  constexpr bottom_idx(const bottom_idx &rhs) = default;
  constexpr bottom_idx &operator=(const bottom_idx &rhs) = default;

  constexpr int32_t to_top_idx() const { return HEIGHT - 1 - idx_btm_; }
  constexpr int32_t to_visible_top_idx() const {
    return VISIBLE_HEIGHT - 1 - idx_btm_;
  }

  constexpr bottom_idx &set_top_idx(uint32_t idx_top) {
    idx_btm_ = 39 - idx_top;
    return *this;
  }

  constexpr bottom_idx &operator=(int32_t idx_btm) {
    idx_btm_ = idx_btm;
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
  int32_t idx_btm_;
};

// 俄罗斯方块场地有40格高
// 游戏中只显示下20格
// 所以y轴初始坐标为22
// （显示区域外的）左上角为（0,0）
// BLOCK_DATA block::data::{i, o, t, s, z, j, l}
template <typename BLOCK_DATA> Vector2 get_init_position() {
  if constexpr (BLOCK_DATA::DIM == 2) {
    // o block
    return Vector2(4, 17);
  } else if constexpr (BLOCK_DATA::DIM == 3 || BLOCK_DATA::DIM == 4) {
    // l j s z t i block
    return Vector2(3, 17);
  } else {
    static_assert(false, "unsupported block dim");
  }
  std::unreachable();
}

// 当前活动方块的坐标
extern int32_t active_block_pos_x;
extern bottom_idx active_block_pos_y;

extern block::direction active_block_direction;
extern block::data::block_type active_block_type;
extern block::data::block_type hold_block_type;

extern std::array<block::data::block_type, constant::CANDIDATE_BLOCK_CNT>
    candidate_block;
extern uint8_t active_block_idx;

enum class move_direction {
  left,
  right,
  down,
};

bool move_active_block(move_direction direction);
bool rotate_active_block(block::direction::rotate_direction d);
bool add_active_block();

template <core::block::data::block_type type>
const typename block::to_block_data<type>::type::data_type &get_active_block() {
  return block::to_block_data<type>::type::data[active_block_direction];
}

enum class play_mode{
  normal = 0,

  // exercise fill middle
  // left middle blank
  fill_middle,

  // exercise fill side
  // left side blank
  fill_side,
};

bool init(play_mode mode);
bool init();

void down_freeze();
void get_ghost_position(int32_t &ghost_pos_x, bottom_idx &ghost_pos_y);
void hold();

}; // namespace matrix
} // namespace core
} // namespace game_play
} // namespace c4wt