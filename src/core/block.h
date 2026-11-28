#pragma once
#include <array>
#include <cstdint>
#include <cstdio>

namespace c4wt {
namespace core {
namespace block {

namespace data {

constexpr static uint8_t MAX_STAT = 4;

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

private:
  block_container_type<DIM> data_;
};
} // namespace data

class stat {
public:
  constexpr stat() : s_(0) {}
  operator uint8_t() const { return s_; }
  uint8_t operator++() {
    ++s_;
    s_ %= data::MAX_STAT;
    return s_;
  }
  uint8_t operator--() {
    --s_;
    s_ %= data::MAX_STAT;
    return s_;
  }

private:
  uint8_t s_;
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

  constexpr static uint32_t DIM = BLOCK_DATA::DIM;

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