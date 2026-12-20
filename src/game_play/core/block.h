#pragma once
#include <array>
#include <cstdint>
#include <map>
#include <utility>

namespace c4wt {
namespace game_play {
namespace core {
namespace block {

namespace data {

enum class block_type : uint8_t {
  i = 0, // 0
  o,     // 1
  t,     // 2
  j,     // 3
  l,     // 4
  s,     // 5
  z,     // 6
  MAX,
};

constexpr static uint8_t MAX_STAT = 4;
constexpr static uint8_t MAX_STAT_MASK = 3;

enum class tile_state {
  empty = 0,   // 空
  filled,      // 参与碰撞检测，参与消除
  placeholder, // 不参与碰撞检测，参与消除，用于堆两边练习中的中间占位符
};

struct tile {
  tile_state state_;
  uint8_t tile_idx_;
};

template <int SIZE>
using block_data_type = std::array<std::array<tile, SIZE>, SIZE>;

template <int SIZE>
using block_container_type = std::array<block_data_type<SIZE>, MAX_STAT>;

struct t {
  constexpr static uint32_t DIM = 3;
  constexpr static block_type NAME = block_type::t;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;
  using data_type = block_data_type<DIM>;

  constexpr static block_container_type<DIM> data{{
      {{
          // stat 0
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 0},
           tile{tile_state::empty, 0}},
          {tile{tile_state::filled, 1}, tile{tile_state::filled, 2},
           tile{tile_state::filled, 3}},
          {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
           tile{tile_state::empty, 0}},
      }},
      {{
          // stat 1
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
           tile{tile_state::empty, 0}},
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
           tile{tile_state::filled, 0}},
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
           tile{tile_state::empty, 0}},
      }},
      {{
          // stat 2
          {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
           tile{tile_state::empty, 0}},
          {tile{tile_state::filled, 3}, tile{tile_state::filled, 2},
           tile{tile_state::filled, 1}},
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 0},
           tile{tile_state::empty, 0}},
      }},
      {{
          // stat 3
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
           tile{tile_state::empty, 0}},
          {tile{tile_state::filled, 0}, tile{tile_state::filled, 2},
           tile{tile_state::empty, 0}},
          {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
           tile{tile_state::empty, 0}},
      }},
  }};
};

struct l {
  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static block_type NAME = block_type::l;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

  constexpr static block_container_type<DIM> data{
      {{{
           // stat 0
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 0}},
           {tile{tile_state::filled, 1}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 3}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 1
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::filled, 0}},
       }},
       {{
           // stat 2
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 3}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 1}},
           {tile{tile_state::filled, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 3
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
            tile{tile_state::empty, 0}},
       }}}};
};

struct j {
  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static block_type NAME = block_type::j;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

  constexpr static block_container_type<DIM> data{
      {{{
           // stat 0
           {tile{tile_state::filled, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 1}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 3}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 1
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
            tile{tile_state::filled, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 2
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 3}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 1}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 0}},
       }},
       {{
           // stat 3
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 1},
            tile{tile_state::empty, 0}},
       }}}};
};

struct s {
  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static block_type NAME = block_type::s;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

  constexpr static block_container_type<DIM> data{
      {{{
           // stat 0
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 0},
            tile{tile_state::filled, 1}},
           {tile{tile_state::filled, 2}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 1
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::filled, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 1}},
       }},
       {{
           // stat 2
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::filled, 2}},
           {tile{tile_state::filled, 1}, tile{tile_state::filled, 0},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 3
           {tile{tile_state::filled, 1}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
       }}}};
};

struct z {
  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static block_type NAME = block_type::z;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

  constexpr static block_container_type<DIM> data{
      {{{
           // stat 0
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 1},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 3}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 1
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 1}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}},
       }},
       {{
           // stat 2
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 3}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
            tile{tile_state::filled, 0}},
       }},
       {{
           // stat 3
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 1}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}},
       }}}};
};

struct o {
  constexpr static uint32_t DIM = 2;
  using data_type = block_data_type<DIM>;
  constexpr static block_type NAME = block_type::o;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 0;

  constexpr static block_container_type<DIM> data{
      {{{
           // stat 0
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 1}},
           {tile{tile_state::filled, 2}, tile{tile_state::filled, 3}},
       }},
       {{
           // stat 1
           {tile{tile_state::filled, 2}, tile{tile_state::filled, 0}},
           {tile{tile_state::filled, 3}, tile{tile_state::filled, 1}},
       }},
       {{
           // stat 2
           {tile{tile_state::filled, 3}, tile{tile_state::filled, 2}},
           {tile{tile_state::filled, 1}, tile{tile_state::filled, 0}},
       }},
       {{
           // stat 3
           {tile{tile_state::filled, 1}, tile{tile_state::filled, 3}},
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 2}},
       }}}};
};

struct i {
  constexpr static uint32_t DIM = 4;
  using data_type = block_data_type<DIM>;
  constexpr static block_type NAME = block_type::i;
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 2;

  constexpr static block_container_type<DIM> data{
      {{{
           // stat 0
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 0}, tile{tile_state::filled, 1},
            tile{tile_state::filled, 2}, tile{tile_state::filled, 3}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
       }},
       {{
           // stat 1
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 1}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 2}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::filled, 3}, tile{tile_state::empty, 0}},
       }},
       {{
           // stat 2
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::filled, 3}, tile{tile_state::filled, 2},
            tile{tile_state::filled, 1}, tile{tile_state::filled, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::empty, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
       }},
       {{
           // stat 3
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 3},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 2},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 1},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
           {tile{tile_state::empty, 0}, tile{tile_state::filled, 0},
            tile{tile_state::empty, 0}, tile{tile_state::empty, 0}},
       }}}};
};
} // namespace data

template <data::block_type> struct to_block_data {};

template <> struct to_block_data<data::block_type::i> {
  using type = data::i;
};

template <> struct to_block_data<data::block_type::o> {
  using type = data::o;
};

template <> struct to_block_data<data::block_type::t> {
  using type = data::t;
};

template <> struct to_block_data<data::block_type::s> {
  using type = data::s;
};

template <> struct to_block_data<data::block_type::z> {
  using type = data::z;
};

template <> struct to_block_data<data::block_type::l> {
  using type = data::l;
};

template <> struct to_block_data<data::block_type::j> {
  using type = data::j;
};

class direction {
public:
  enum class rotate_direction {
    clock_wise,
    counter_clock_wise,
  };

  explicit constexpr direction(uint8_t s = 0) : s_(s) {}
  operator uint8_t() const { return s_; }

  direction &operator=(const direction &rhs) {
    if (this != &rhs) {
      s_ = rhs.s_;
    }
    return *this;
  }

  direction next_clock_wise() const { return operator+(1); }

  direction next_counter_clock_wise() const { return operator-(1); }

  direction &rotate(rotate_direction d) {
    switch (d) {
    case rotate_direction::clock_wise: {
      operator++();
    } break;
    case rotate_direction::counter_clock_wise: {
      operator--();
      break;
    }
    }
    return *this;
  }

  void reset() { s_ = 0; }

private:
  uint8_t operator++() {
    ++s_;
    s_ = s_ & data::MAX_STAT_MASK;
    return s_;
  }
  uint8_t operator--() {
    --s_;
    s_ = s_ & data::MAX_STAT_MASK;
    return s_;
  }

  direction operator+(uint8_t i) const {
    return direction((s_ + i) & data::MAX_STAT_MASK);
  }

  direction operator-(uint8_t i) const {
    return direction((s_ - i) & data::MAX_STAT_MASK);
  }

private:
  uint8_t s_;
};

// 没有踢墙表的方块
// 哪个方块没有踢墙表呢，好难猜啊
// 右为x轴正方向
// 上为y轴正方向
template <uint8_t wall_kick_idx> struct wall_kick_map {};

// j l s t z 方块踢墙表
template <> struct wall_kick_map<1> {
  const static inline std::map<
      std::pair<direction /* from */, direction /* to */>,
      std::array<std::pair<int8_t, int8_t>,
                 5> /* move direction (0, 0) at left-bottom */>
      map{
          // 0->R
          {std::make_pair(direction(0), direction(1)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, 1),
            std::make_pair(0, -2), std::make_pair(-1, -2)}},
          // R->0
          {std::make_pair(direction(1), direction(0)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, -1),
            std::make_pair(0, 2), std::make_pair(1, 2)}},
          // R->2
          {std::make_pair(direction(1), direction(2)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, -1),
            std::make_pair(0, 2), std::make_pair(1, 2)}},
          // 2->R
          {std::make_pair(direction(2), direction(1)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, 1),
            std::make_pair(0, -2), std::make_pair(-1, -2)}},
          // 2->L
          {std::make_pair(direction(2), direction(3)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, 1),
            std::make_pair(0, -2), std::make_pair(+1, -2)}},
          // L->2
          {std::make_pair(direction(3), direction(2)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, -1),
            std::make_pair(0, 2), std::make_pair(-1, 2)}},
          // L->0
          {std::make_pair(direction(3), direction(0)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, -1),
            std::make_pair(0, 2), std::make_pair(-1, 2)}},
          // 0->L
          {std::make_pair(direction(0), direction(3)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, 1),
            std::make_pair(0, -2), std::make_pair(1, -2)}},
  };
};

// i 方块踢墙表
template <> struct wall_kick_map<2> {
  const static inline std::map<
      std::pair<direction /* from */, direction /* to */>,
      std::array<std::pair<int8_t, int8_t>,
                 5> /* move direction (0, 0) at left-bottom */>
      map{
          // 0->R
          {std::make_pair(direction(0), direction(1)),
           {std::make_pair(0, 0), std::make_pair(-2, 0), std::make_pair(1, 0),
            std::make_pair(-2, -1), std::make_pair(1, 2)}},
          // R->0
          {std::make_pair(direction(1), direction(0)),
           {std::make_pair(0, 0), std::make_pair(2, 0), std::make_pair(-1, 0),
            std::make_pair(2, 1), std::make_pair(-1, -2)}},
          // R->2
          {std::make_pair(direction(1), direction(2)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(2, 0),
            std::make_pair(-1, 2), std::make_pair(2, -1)}},
          // 2->R
          {std::make_pair(direction(2), direction(1)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(-2, 0),
            std::make_pair(1, -2), std::make_pair(-2, 1)}},
          // 2->L
          {std::make_pair(direction(2), direction(3)),
           {std::make_pair(0, 0), std::make_pair(2, 0), std::make_pair(-1, 0),
            std::make_pair(2, 1), std::make_pair(-1, -2)}},
          // L->2
          {std::make_pair(direction(3), direction(2)),
           {std::make_pair(0, 0), std::make_pair(-2, 0), std::make_pair(1, 0),
            std::make_pair(-2, -1), std::make_pair(1, 2)}},
          // L->0
          {std::make_pair(direction(3), direction(0)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(-2, 0),
            std::make_pair(1, -2), std::make_pair(-2, 1)}},
          // 0->L
          {std::make_pair(direction(0), direction(3)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(2, 0),
            std::make_pair(-1, 2), std::make_pair(2, -1)}},
  };
};

} // namespace block
} // namespace core
} // namespace game_play
} // namespace c4wt