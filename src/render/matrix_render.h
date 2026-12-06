#pragma once

#include "constant/constant.h"
#include "core/playground.h"

#include "render/constant.h "

namespace c4wt {
namespace render {

constexpr int32_t dash_size = 10;
constexpr int32_t space_size = 10;

void render_background();
void render_playground();
void render_active_block();
void render_ghost();

inline void render_matrix() {
  render_background();
  render_playground();
  render_active_block();
  render_ghost();
}

} // namespace render
} // namespace c4wt
