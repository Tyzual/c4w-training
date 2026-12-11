#include "game_play/input/input.h"

#include "game_play/core/playground.h"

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
  const bool is_left_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_left)]);
  const bool is_right_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_right)]);
  const bool is_j_key_pressed =
      IsKeyPressed(key_config::key_map[static_cast<uint8_t>(
          key_config::key::rotate_clock_wise)]);
  const bool is_k_key_pressed =
      IsKeyPressed(key_config::key_map[static_cast<uint8_t>(
          key_config::key::rotate_counter_clock_wise)]);
  const bool is_s_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_down)]);
  const bool is_l_key_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::hold)]);
  const bool is_space_pressed = IsKeyPressed(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_bottom)]);
  const bool is_left_key_down = IsKeyDown(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_left)]);
  const bool is_right_key_down = IsKeyDown(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_right)]);
  const bool is_s_key_down = IsKeyDown(
      key_config::key_map[static_cast<uint8_t>(key_config::key::move_down)]);

  const bool is_left_key_released = IsKeyReleased(KEY_A);
  const bool is_right_key_released = IsKeyReleased(KEY_D);
  const bool is_s_key_released = IsKeyReleased(KEY_S);

  if (is_left_key_released || is_right_key_released || is_s_key_released) {
    key_pressed_duration = 0;
    first_locked = false;
    move_threshold = FIST_LOCK_THRESHOLD;
  }

  if (is_left_key_down || is_right_key_down || is_s_key_down) {
    key_pressed_duration += GetFrameTime();

    if (key_pressed_duration >= move_threshold) {
      key_pressed_duration -= move_threshold;
      if (!first_locked) {
        move_threshold = MOVE_THRSHOLD;
        first_locked = true;
      }
      if (is_left_key_down) {
        move_active_block(core::matrix::move_direction::left);
      } else if (is_right_key_down) {
        move_active_block(core::matrix::move_direction::right);
      } else if (is_s_key_down) {
        move_active_block(core::matrix::move_direction::down);
      }
    }
  }

  if (is_left_key_pressed) {
    move_active_block(core::matrix::move_direction::left);
  }

  if (is_right_key_pressed) {
    move_active_block(core::matrix::move_direction::right);
  }

  if (is_s_key_pressed) {
    if (!move_active_block(core::matrix::move_direction::down)) {
      core::matrix::down_freeze();
    }
  }

  if (is_j_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::clock_wise);
  }
  if (is_k_key_pressed) {
    core::matrix::rotate_active_block(
        core::block::direction::rotate_direction::counter_clock_wise);
  }

  if (is_space_pressed) {
    core::matrix::down_freeze();
  }

  if (is_l_key_pressed) {
    core::matrix::hold();
  }
}

namespace key_config {
std::array<int, static_cast<size_t>(key::MAX)> key_map{
    KEY_A, KEY_D, KEY_S, KEY_SPACE, KEY_J, KEY_K, KEY_L};

static void
generate_default_config(const std::filesystem::path &conf_file_path) {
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
    generate_default_config(conf_file);
  } else {
    if (!load_config(conf_file)) {
      generate_default_config(conf_file);
    }
  }
}

} // namespace key_config
} // namespace input
} // namespace game_play
} // namespace c4wt