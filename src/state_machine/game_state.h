#pragma once

namespace c4wt {
namespace game_state {

extern bool running;

void init();

void change_to_main_screen();
void change_to_game_play();
void change_to_key_config();
} // namespace game_state

namespace current_state {
void handle_input();
void render();
} // namespace current_state
} // namespace c4wt