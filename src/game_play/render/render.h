#pragma once

#include "raylib.h"

#include "game_play/render/matrix_render.h"

namespace c4wt {
namespace game_play {
namespace render {

extern void init();

extern void render_candidate_block();
extern void render_hold_block();

inline void render() {
  BeginDrawing();
  {
    ClearBackground(RAYWHITE);
    render_matrix();
    render_candidate_block();
    render_hold_block();
  }
  EndDrawing();
}

} // namespace render
} // namespace game_play
} // namespace c4wt