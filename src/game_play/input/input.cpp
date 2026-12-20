#include "game_play/input/input.h"

#include "game_play/core/playground.h"
#include "state_machine/game_state.h"

#include "raylib.h"

#include <filesystem>
#include <fstream>

namespace c4wt {
namespace game_play {
namespace input {

static float key_pressed_duration = 0;

// seconds
constexpr float MOVE_THRSHOLD = 0.05;
constexpr float FIST_LOCK_THRESHOLD = 0.15;
static float move_threshold = FIST_LOCK_THRESHOLD;

static bool first_locked = false;

void handle_input() {
  const bool left_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_left)]);
  const bool right_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_right)]);
  const bool rotate_clock_wite_key_pressed =
      IsKeyPressed(key_config::key_map[static_cast<uint8_t>(
          key_config::key::rotate_clock_wise)]);
  const bool rotate_conter_clock_wite_key_pressed =
      IsKeyPressed(key_config::key_map[static_cast<uint8_t>(
          key_config::key::rotate_counter_clock_wise)]);
  const bool reset_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::reset)]);
  const bool move_down_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_down)]);
  const bool hold_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::hold)]);
  const bool move_bottom_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_bottom)]);
  const bool ret_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::ret)]);
  const bool left_key_down = IsKeyDown(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_left)]);
  const bool right_key_down = IsKeyDown(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_right)]);
  const bool move_down_key_down = IsKeyDown(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_down)]);

  const bool is_left_key_released = IsKeyReleased(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_left)]);
  const bool is_right_key_released = IsKeyReleased(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_right)]);

  const bool is_down_key_released = IsKeyReleased(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_down)]);

  if (is_left_key_released || is_right_key_released || is_down_key_released) {
    key_pressed_duration = 0;
    first_locked = false;
    move_threshold = FIST_LOCK_THRESHOLD;
  }

  if (left_key_down || right_key_down || move_down_key_down) {
    key_pressed_duration += GetFrameTime();

    if (key_pressed_duration >= move_threshold) {
      key_pressed_duration -= move_threshold;
      if (!first_locked) {
        move_threshold = MOVE_THRSHOLD;
        first_locked = true;
      }
      if (left_key_down) {
        move_active_block(core::matrix::move_direction::left);
      } else if (right_key_down) {
        move_active_block(core::matrix::move_direction::right);
      } else if (move_down_key_down) {
        move_active_block(core::matrix::move_direction::down);
      }
    }
  }

  if (left_key_pressed) {
    move_active_block(core::matrix::move_direction::left);
  }

  if (right_key_pressed) {
    move_active_block(core::matrix::move_direction::right);
  }

  if (move_down_key_pressed) {
    if (!move_active_block(core::matrix::move_direction::down)) {
      core::matrix::down_freeze();
    }
  }

  if (rotate_clock_wite_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::clock_wise);
  }
  if (rotate_conter_clock_wite_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::counter_clock_wise);
  }

  if (move_bottom_pressed) {
    core::matrix::down_freeze();
  }

  if (hold_key_pressed) {
    core::matrix::hold();
  }

  if (reset_key_pressed) {
    game_play::core::matrix::init();
  }

  if (ret_pressed) {
    game_state::change_to_main_screen();
  }

  if (auto key = GetKeyPressed(); key == KEY_ESCAPE) {
    game_state::change_to_main_screen();
  }
}

namespace key_config {
std::array<int, static_cast<size_t>(key::MAX)> key_map{
    KEY_A, KEY_D, KEY_S, KEY_SPACE, KEY_J, KEY_K, KEY_L, KEY_E, KEY_Q};

void save_config(const std::filesystem::path &conf_file_path) {
  std::fstream fs = std::fstream(
      conf_file_path, std::ios::out | std::ios::trunc | std::ios::binary);
  fs.write(reinterpret_cast<const char *>(key_map.data()), sizeof(key_map));
}

static bool load_config(const std::filesystem::path &conf_file_path) {
  if (!std::filesystem::exists(conf_file_path) &&
      !std::filesystem::is_regular_file(conf_file_path)) {
    return false;
  }
  std::ifstream fs;
  fs.open(conf_file_path, std::ios::in | std::ios::binary);
  if (!fs.is_open()) {
    return false;
  }
  fs.seekg(0, std::ios::end);
  auto file_size = fs.tellg();
  if (file_size != sizeof(key_map)) {
    return false;
  }
  fs.seekg(0);
  fs.read(reinterpret_cast<char *>(key_map.data()), sizeof(key_map));

  return true;
}

void init() {
  std::filesystem::path application_path(GetApplicationDirectory());
  auto conf_dir = application_path / "conf";
  auto conf_file = conf_dir / "key_conf.dat";
  bool conf_file_exist = std::filesystem::exists(conf_file);
  if (conf_file_exist && !std::filesystem::is_regular_file(conf_file)) {
    std::filesystem::remove_all(conf_file);
    conf_file_exist = false;
  }

  if (!conf_file_exist) {
    if (!std::filesystem::exists(conf_dir)) {
      std::filesystem::create_directory(conf_dir);
    }
    save_config(conf_file);
  } else {
    if (!load_config(conf_file)) {
      save_config(conf_file);
    }
  }
}

void save_config() {
  std::filesystem::path application_path(GetApplicationDirectory());
  auto conf_dir = application_path / "conf";
  auto conf_file = conf_dir / "key_conf.dat";
  bool conf_file_exist = std::filesystem::exists(conf_file);
  if (conf_file_exist) {
    std::filesystem::remove_all(conf_file);
  }
  if (!std::filesystem::exists(conf_dir)) {
    std::filesystem::create_directory(conf_dir);
  }
  save_config(conf_file);
}

} // namespace key_config
} // namespace input
} // namespace game_play
} // namespace c4wt