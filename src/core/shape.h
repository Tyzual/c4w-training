#include <array>
#include <cstdint>
#include <cstdio>

namespace core {
namespace block {

class stat {
public:
  constexpr static uint8_t MAX_STAT = 4;
  constexpr stat() : s_(0) {}
  operator uint8_t() const { return s_; }
  uint8_t operator++() {
    ++s_;
    s_ %= MAX_STAT;
    return s_;
  }
  uint8_t operator--() {
    --s_;
    s_ %= MAX_STAT;
    return s_;
  }

private:
  uint8_t s_;
};

template <int SIZE>
using shape_container_type =
    std::array<std::array<std::array<int, SIZE>, SIZE>, stat::MAX_STAT>;

template <int SIZE> using shape_type = std::array<std::array<int, SIZE>, SIZE>;

enum class direction {
  clock_wise,
  counter_clock_wise,
};

template <typename IMPL> class base {
public:
  constexpr base() {}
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

  const auto &get_current_block_shape() const {
    return (static_cast<const IMPL *>(this)
                ->get_shape())[static_cast<uint8_t>(current_stat_)];
  }

  void print() const {
    const auto &shape = get_current_block_shape();
    printf("===============\n");
    for (const auto &line : shape) {
      for (const auto &row : line) {
        if (row == 0) {
          printf(".");
        } else {
          printf("x");
        }
      }
      printf("\n");
    }
    printf("===============\n");
  }

protected:
  stat current_stat_;
};

class t : public base<t> {
public:
  constexpr t()
      : shape_{{
            {{
                // stat 0
                {0, 1, 0},
                {1, 1, 1},
                {0, 0, 0},
            }},
            {{
                // stat 1
                {0, 1, 0},
                {0, 1, 1},
                {0, 1, 0},
            }},
            {{
                // stat 2
                {0, 0, 0},
                {1, 1, 1},
                {0, 1, 0},
            }},
            {{
                // stat 1
                {0, 1, 0},
                {1, 1, 0},
                {0, 1, 0},
            }},
        }} {}

  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 3;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

class l : public base<l> {
public:
  constexpr l()
      : shape_{{{{
                    // stat 0
                    {0, 0, 1},
                    {1, 1, 1},
                    {0, 0, 0},
                }},
                {{
                    // stat 1
                    {0, 1, 0},
                    {0, 1, 0},
                    {0, 1, 1},
                }},
                {{
                    // stat 2
                    {0, 0, 0},
                    {1, 1, 1},
                    {1, 0, 0},
                }},
                {{
                    // stat 3
                    {1, 1, 0},
                    {0, 1, 0},
                    {0, 1, 0},
                }}}} {}
  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 3;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

class j : public base<j> {
public:
  constexpr j()
      : shape_{{{{
                    // stat 0
                    {1, 0, 0},
                    {1, 1, 1},
                    {0, 0, 0},
                }},
                {{
                    // stat 1
                    {0, 1, 1},
                    {0, 1, 0},
                    {0, 1, 0},
                }},
                {{
                    // stat 2
                    {0, 0, 0},
                    {1, 1, 1},
                    {0, 0, 1},
                }},
                {{
                    // stat 3
                    {0, 1, 0},
                    {0, 1, 0},
                    {1, 1, 0},
                }}}} {}
  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 3;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

class s : public base<s> {
public:
  constexpr s()
      : shape_{{{{
                    // stat 0
                    {0, 1, 1},
                    {1, 1, 0},
                    {0, 0, 0},
                }},
                {{
                    // stat 1
                    {0, 1, 0},
                    {0, 1, 1},
                    {0, 0, 1},
                }},
                {{
                    // stat 2
                    {0, 0, 0},
                    {0, 1, 1},
                    {1, 1, 0},
                }},
                {{
                    // stat 3
                    {1, 0, 0},
                    {1, 1, 0},
                    {0, 1, 0},
                }}}} {}

  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 3;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

class z : public base<z> {
public:
  constexpr z()
      : shape_{{{{
                    // stat 0
                    {1, 1, 0},
                    {0, 1, 1},
                    {0, 0, 0},
                }},
                {{
                    // stat 1
                    {0, 0, 1},
                    {0, 1, 1},
                    {0, 1, 0},
                }},
                {{
                    // stat 2
                    {0, 0, 0},
                    {1, 1, 0},
                    {0, 1, 1},
                }},
                {{
                    // stat 3
                    {0, 1, 0},
                    {1, 1, 0},
                    {1, 0, 0},
                }}}} {}
  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 3;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

class o : public base<o> {
public:
  constexpr o()
      : shape_{{{{
                    // stat 0
                    {1, 1},
                    {1, 1},
                }},
                {{
                    // stat 1
                    {1, 1},
                    {1, 1},
                }},
                {{
                    // stat 2
                    {1, 1},
                    {1, 1},
                }},
                {{
                    // stat 3
                    {1, 1},
                    {1, 1},
                }}}} {}

  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 2;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

class i : public base<i> {
public:
  constexpr i()
      : shape_{{{{
                    // stat 0
                    {0, 0, 0, 0},
                    {1, 1, 1, 1},
                    {0, 0, 0, 0},
                    {0, 0, 0, 0},
                }},
                {{
                    // stat 1
                    {0, 0, 1, 0},
                    {0, 0, 1, 0},
                    {0, 0, 1, 0},
                    {0, 0, 1, 0},
                }},
                {{
                    // stat 2
                    {0, 0, 0, 0},
                    {0, 0, 0, 0},
                    {1, 1, 1, 1},
                    {0, 0, 0, 0},
                }},
                {{
                    // stat 3
                    {0, 1, 0, 0},
                    {0, 1, 0, 0},
                    {0, 1, 0, 0},
                    {0, 1, 0, 0},
                }}}} {}

  const auto &get_shape() const { return shape_; }

  constexpr static uint32_t DIM = 4;
  using s_type = shape_type<DIM>;
  using sc_type = shape_container_type<DIM>;

private:
  sc_type shape_;
};

} // namespace block
} // namespace core
