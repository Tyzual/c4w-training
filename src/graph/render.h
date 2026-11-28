#pragma once

#include "raylib.h"

#include "graph/matrix_render.h"

namespace c4wt {
namespace render {
void render() {
  BeginDrawing();
  {
    ClearBackground(RAYWHITE);
    render_matrix();
  }
  EndDrawing();
}
} // namespace render

} // namespace c4wt
