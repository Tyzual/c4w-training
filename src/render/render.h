#pragma once

#include "raylib.h"

#include "render/matrix_render.h"

namespace c4wt {
namespace render {

extern void init();

extern void render_candidate_block();
inline void render() {
  BeginDrawing();
  {
    ClearBackground(RAYWHITE);
    render_matrix();
    render_candidate_block();
  }
  EndDrawing();
}

} // namespace render

} // namespace c4wt
