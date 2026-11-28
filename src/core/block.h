#pragma once
#include <array>
#include <cstdint>
#include <cstdio>
#include <map>
#include <utility>

namespace c4wt {
namespace core {
namespace block {

namespace data {

constexpr static uint8_t MAX_STAT = 4;
constexpr static uint8_t MAX_STAT_MASK = 3;

struct tile {
  int dot_;
  uint8_t tile_idx_;
};

template <int SIZE>
using block_data_type = std::array<std::array<tile, SIZE>, SIZE>;

template <int SIZE>
using block_container_type = std::array<block_data_type<SIZE>, MAX_STAT>;

class t {
public:
  constexpr t()
      : data_{{
            {{
                // stat 0
                {tile{0, 0}, tile{1, 0}, tile{0, 0}},
                {tile{1, 1}, tile{1, 2}, tile{1, 3}},
                {tile{0, 0}, tile{0, 0}, tile{0, 0}},
            }},
            {{
                // stat 1
                {tile{0, 0}, tile{1, 1}, tile{0, 0}},
                {tile{0, 0}, tile{1, 2}, tile{1, 0}},
                {tile{0, 0}, tile{1, 3}, tile{0, 0}},
            }},
            {{
                // stat 2
                {tile{0, 0}, tile{0, 0}, tile{0, 0}},
                {tile{1, 3}, tile{1, 2}, tile{1, 1}},
                {tile{0, 0}, tile{1, 0}, tile{0, 0}},
            }},
            {{
                // stat 3
                {tile{0, 0}, tile{1, 3}, tile{0, 0}},
                {tile{1, 0}, tile{1, 2}, tile{0, 0}},
                {tile{0, 0}, tile{1, 1}, tile{0, 0}},
            }},
        }} {}

  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 3;
  constexpr static char NAME = 't';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;
  using data_type = block_data_type<DIM>;

private:
  block_container_type<DIM> data_;
};

class l {
public:
  constexpr l()
      : data_{{{{
                   // stat 0
                   {tile{0, 0}, tile{0, 0}, tile{1, 0}},
                   {tile{1, 1}, tile{1, 2}, tile{1, 3}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 1
                   {tile{0, 0}, tile{1, 1}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 3}, tile{1, 0}},
               }},
               {{
                   // stat 2
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 3}, tile{1, 2}, tile{1, 1}},
                   {tile{1, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 3
                   {tile{1, 0}, tile{1, 3}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 1}, tile{0, 0}},
               }}}} {}
  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static char NAME = 'l';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

private:
  block_container_type<DIM> data_;
};

class j {
public:
  constexpr j()
      : data_{{{{
                   // stat 0
                   {tile{1, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 1}, tile{1, 2}, tile{1, 3}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 1
                   {tile{0, 0}, tile{1, 1}, tile{1, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 3}, tile{0, 0}},
               }},
               {{
                   // stat 2
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 3}, tile{1, 2}, tile{1, 1}},
                   {tile{0, 0}, tile{0, 0}, tile{1, 0}},
               }},
               {{
                   // stat 3
                   {tile{0, 0}, tile{1, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}},
                   {tile{1, 0}, tile{1, 1}, tile{0, 0}},
               }}}} {}
  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static char NAME = 'j';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

private:
  block_container_type<DIM> data_;
};

class s {
public:
  constexpr s()
      : data_{{{{
                   // stat 0
                   {tile{0, 0}, tile{1, 0}, tile{1, 1}},
                   {tile{1, 2}, tile{1, 3}, tile{0, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 1
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 3}, tile{1, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{1, 1}},
               }},
               {{
                   // stat 2
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 3}, tile{1, 2}},
                   {tile{1, 1}, tile{1, 0}, tile{0, 0}},
               }},
               {{
                   // stat 3
                   {tile{1, 1}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 0}, tile{1, 3}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}},
               }}}} {}

  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static char NAME = 's';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

private:
  block_container_type<DIM> data_;
};

class z {
public:
  constexpr z()
      : data_{{{{
                   // stat 0
                   {tile{1, 0}, tile{1, 1}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{1, 3}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 1
                   {tile{0, 0}, tile{0, 0}, tile{1, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{1, 1}},
                   {tile{0, 0}, tile{1, 3}, tile{0, 0}},
               }},
               {{
                   // stat 2
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 3}, tile{1, 2}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 1}, tile{1, 0}},
               }},
               {{
                   // stat 3
                   {tile{0, 0}, tile{1, 3}, tile{0, 0}},
                   {tile{1, 1}, tile{1, 2}, tile{0, 0}},
                   {tile{1, 0}, tile{0, 0}, tile{0, 0}},
               }}}} {}
  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 3;
  using data_type = block_data_type<DIM>;
  constexpr static char NAME = 'z';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 1;

private:
  block_container_type<DIM> data_;
};

class o {
public:
  constexpr o()
      : data_{{{{
                   // stat 0
                   {tile{1, 0}, tile{1, 1}},
                   {tile{1, 2}, tile{1, 3}},
               }},
               {{
                   // stat 1
                   {tile{1, 2}, tile{1, 0}},
                   {tile{1, 3}, tile{1, 1}},
               }},
               {{
                   // stat 2
                   {tile{1, 3}, tile{1, 2}},
                   {tile{1, 1}, tile{1, 0}},
               }},
               {{
                   // stat 3
                   {tile{1, 1}, tile{1, 3}},
                   {tile{1, 0}, tile{1, 2}},
               }}}} {}

  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 2;
  using data_type = block_data_type<DIM>;
  constexpr static char NAME = 'o';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 0;

private:
  block_container_type<DIM> data_;
};

class i {
public:
  constexpr i()
      : data_{{{{
                   // stat 0
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 0}, tile{1, 1}, tile{1, 2}, tile{1, 3}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 1
                   {tile{0, 0}, tile{0, 0}, tile{1, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{1, 1}, tile{0, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{1, 2}, tile{0, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{1, 3}, tile{0, 0}},
               }},
               {{
                   // stat 2
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}, tile{0, 0}},
                   {tile{1, 3}, tile{1, 2}, tile{1, 1}, tile{1, 0}},
                   {tile{0, 0}, tile{0, 0}, tile{0, 0}, tile{0, 0}},
               }},
               {{
                   // stat 3
                   {tile{0, 0}, tile{1, 3}, tile{0, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 2}, tile{0, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 1}, tile{0, 0}, tile{0, 0}},
                   {tile{0, 0}, tile{1, 0}, tile{0, 0}, tile{0, 0}},
               }}}} {}

  const auto &get_data() const { return data_; }

  constexpr static uint32_t DIM = 4;
  using data_type = block_data_type<DIM>;
  constexpr static char NAME = 'i';
  constexpr static uint8_t WALL_KICK_TABLE_IDX = 2;

private:
  block_container_type<DIM> data_;
};
} // namespace data

class stat {
public:
  constexpr stat(uint8_t s = 0) : s_(s) {}
  operator uint8_t() const { return s_; }
  uint8_t operator++() {
    ++s_;
    s_ &= data::MAX_STAT_MASK;
    return s_;
  }
  uint8_t operator--() {
    --s_;
    s_ &= data::MAX_STAT_MASK;
    return s_;
  }

  stat operator+(uint8_t i) const {
    return stat((s_ + i) & data::MAX_STAT_MASK);
  }

  stat operator-(uint8_t i) const {
    return stat((s_ - i) & data::MAX_STAT_MASK);
  }

private:
  uint8_t s_;
};

// 没有踢墙表的方块
// 哪个方块没有踢墙表呢，好难猜啊
template <uint8_t wall_kick_idx> struct wall_kick_map {};

// j l s t z 方块踢墙表
template <> struct wall_kick_map<1> {
  const static inline std::map<
      std::pair<stat /* from */, stat /* to */>,
      std::array<std::pair<int8_t, int8_t>,
                 5> /* move direction (0, 0) at left-bottom */>
      map{
          // 0->R
          {std::make_pair(stat(0), stat(1)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, 1),
            std::make_pair(0, -2), std::make_pair(-1, -2)}},
          // R->0
          {std::make_pair(stat(1), stat(0)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, -1),
            std::make_pair(0, 2), std::make_pair(1, 2)}},
          // R->2
          {std::make_pair(stat(1), stat(2)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, -1),
            std::make_pair(0, 2), std::make_pair(1, 2)}},
          // 2->R
          {std::make_pair(stat(2), stat(1)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, 1),
            std::make_pair(0, -2), std::make_pair(-1, -2)}},
          // 2->L
          {std::make_pair(stat(2), stat(3)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, 1),
            std::make_pair(0, -2), std::make_pair(+1, -2)}},
          // L->2
          {std::make_pair(stat(3), stat(2)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, -1),
            std::make_pair(0, 2), std::make_pair(-1, 2)}},
          // L->0
          {std::make_pair(stat(3), stat(0)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(-1, -1),
            std::make_pair(0, 2), std::make_pair(-1, 2)}},
          // 0->L
          {std::make_pair(stat(3), stat(0)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(1, 1),
            std::make_pair(0, -2), std::make_pair(1, -2)}},
  };
};

// i 方块踢墙表
template <> struct wall_kick_map<2> {
  const static inline std::map<
      std::pair<stat /* from */, stat /* to */>,
      std::array<std::pair<int8_t, int8_t>,
                 5> /* move direction (0, 0) at left-bottom */>
      map{
          // 0->R
          {std::make_pair(stat(0), stat(1)),
           {std::make_pair(0, 0), std::make_pair(-2, 0), std::make_pair(1, 0),
            std::make_pair(-2, -1), std::make_pair(1, 2)}},
          // R->0
          {std::make_pair(stat(1), stat(0)),
           {std::make_pair(0, 0), std::make_pair(2, 0), std::make_pair(-1, 0),
            std::make_pair(2, 1), std::make_pair(-1, -2)}},
          // R->2
          {std::make_pair(stat(1), stat(2)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(2, 0),
            std::make_pair(-1, 2), std::make_pair(2, -1)}},
          // 2->R
          {std::make_pair(stat(2), stat(1)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(-2, 0),
            std::make_pair(1, -2), std::make_pair(-2, 1)}},
          // 2->L
          {std::make_pair(stat(2), stat(3)),
           {std::make_pair(0, 0), std::make_pair(2, 0), std::make_pair(-1, 0),
            std::make_pair(2, 1), std::make_pair(-1, -2)}},
          // L->2
          {std::make_pair(stat(3), stat(2)),
           {std::make_pair(0, 0), std::make_pair(-2, 0), std::make_pair(1, 0),
            std::make_pair(-2, -1), std::make_pair(1, 2)}},
          // L->0
          {std::make_pair(stat(3), stat(0)),
           {std::make_pair(0, 0), std::make_pair(1, 0), std::make_pair(-2, 0),
            std::make_pair(1, -2), std::make_pair(-2, 1)}},
          // 0->L
          {std::make_pair(stat(3), stat(0)),
           {std::make_pair(0, 0), std::make_pair(-1, 0), std::make_pair(2, 0),
            std::make_pair(-1, 2), std::make_pair(2, -1)}},
  };
};

enum class direction {
  clock_wise,
  counter_clock_wise,
};

template <typename BLOCK_DATA> class tile {
public:
  constexpr tile() {}
  void rotate(direction d) {
    switch (d) {
    case direction::clock_wise:
      ++current_stat_;
      break;
    case direction::counter_clock_wise:
      --current_stat_;
      break;
    }
  }

  const typename BLOCK_DATA::data_type &get_current_block_shape() const {
    return data_.get_data()[current_stat_];
  }

  void print() const {
    const auto &shape = get_current_block_shape();
    printf("===============\n");
    for (const auto &line : shape) {
      for (const auto &row : line) {
        if (row.dot_ == 0) {
          printf(".");
        } else {
          printf("x");
        }
      }
      printf("\n");
    }
    printf("===============\n");
  }

  stat current_stat() const { return current_stat_; }

  constexpr static uint32_t DIM = BLOCK_DATA::DIM;
  constexpr static char BLOCK_NAME = BLOCK_DATA::NAME;
  constexpr static uint8_t WALL_KICK_TABLE_IDX =
      BLOCK_DATA::WALL_KICK_TABLE_IDX;

protected:
  stat current_stat_;
  BLOCK_DATA data_;
};

using i = tile<data::i>;
using o = tile<data::o>;
using t = tile<data::t>;
using j = tile<data::j>;
using l = tile<data::l>;
using s = tile<data::s>;
using z = tile<data::z>;

} // namespace block
} // namespace core
} // namespace c4wt