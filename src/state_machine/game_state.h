#pragma once

#include "game_play/core/playground.h"

namespace c4wt {
namespace game_state {

extern bool running;

void init();

void change_to_main_screen();
void change_to_game_play(game_play::core::matrix::play_mode play_mode);
void change_to_key_config();
} // namespace game_state

namespace current_state {
void handle_input();
void render();
} // namespace current_state
} // namespace c4wt