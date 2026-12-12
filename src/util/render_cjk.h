#pragma once

#include <string>

#include "raylib.h"

namespace c4wt {
namespace util {

struct font_handle {
public:
  font_handle &operator=(const Font &f) {
    UnloadFont(font);
    font = f;
    return *this;
  }

  ~font_handle() { UnloadFont(font); }

private:
  Font font{0};
};

[[nodiscard]] Font draw_cjk(const std::u8string &string, const Rectangle &rect,
                            float font_size, float spacing, Color tint);
} // namespace util
} // namespace c4wt
