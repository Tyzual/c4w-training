#include "core/playground.h"
#include "core/shape.h"
#include "raylib.h"

#define CHECK_PRINT(x)                                                         \
  for (int i = 0; i < 4; ++i) {                                                \
    x.print();                                                                 \
    x.rotate(core::block::direction::clock_wise);                              \
  }                                                                            \
  for (int i = 0; i < 4; ++i) {                                                \
    x.print();                                                                 \
    x.rotate(core::block::direction::counter_clock_wise);                      \
  }

int main(void) {
  core::block::i i_;
  CHECK_PRINT(i_);
  core::block::o o_;
  CHECK_PRINT(o_);
  core::block::j j_;
  CHECK_PRINT(j_);
  core::block::l l_;
  CHECK_PRINT(l_);
  core::block::t t_;
  CHECK_PRINT(t_);
  core::block::s s_;
  CHECK_PRINT(s_);
  core::block::z z_;
  CHECK_PRINT(z_);
  return 0;
}