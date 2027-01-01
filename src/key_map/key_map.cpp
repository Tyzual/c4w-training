#include "key_map/key_map.h"

#include "game_play/core/playground.h"
#include "state_machine/game_state.h"

#include "raylib.h"

#include <filesystem>
#include <fstream>

namespace c4wt {
namespace key_map {

std::array<int, static_cast<size_t>(key::MAX)> keyboard{
    KEY_A, KEY_D, KEY_S, KEY_SPACE, KEY_J, KEY_K, KEY_L, KEY_E, KEY_Q};

std::array<int, static_cast<size_t>(gamepad::MAX)> gamepad_map{
    GAMEPAD_BUTTON_RIGHT_FACE_LEFT, GAMEPAD_BUTTON_RIGHT_FACE_UP,
    GAMEPAD_BUTTON_RIGHT_TRIGGER_1, GAMEPAD_BUTTON_LEFT_TRIGGER_1,
    GAMEPAD_BUTTON_RIGHT_TRIGGER_2};

void save_keyboard_config(const std::filesystem::path &conf_file_path) {
  std::fstream fs = std::fstream(
      conf_file_path, std::ios::out | std::ios::trunc | std::ios::binary);
  fs.write(reinterpret_cast<const char *>(keyboard.data()), sizeof(keyboard));
}

void save_gamepad_config(const std::filesystem::path &conf_file_path) {
  std::fstream fs = std::fstream(
      conf_file_path, std::ios::out | std::ios::trunc | std::ios::binary);
  fs.write(reinterpret_cast<const char *>(gamepad_map.data()),
           sizeof(gamepad_map));
}

static bool load_keyboard_config(const std::filesystem::path &conf_file_path) {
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
  if (file_size != sizeof(keyboard)) {
    return false;
  }
  fs.seekg(0);
  fs.read(reinterpret_cast<char *>(keyboard.data()), sizeof(keyboard));

  return true;
}

static bool load_gamepad_config(const std::filesystem::path &conf_file_path) {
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
  if (file_size != sizeof(gamepad_map)) {
    return false;
  }
  fs.seekg(0);
  fs.read(reinterpret_cast<char *>(gamepad_map.data()), sizeof(gamepad_map));

  return true;
}

void init() {
  std::filesystem::path application_path(GetApplicationDirectory());
  auto conf_dir = application_path / "conf";
  auto key_conf_file = conf_dir / "key_conf.dat";
  bool key_conf_file_exist = std::filesystem::exists(key_conf_file);
  if (key_conf_file_exist && !std::filesystem::is_regular_file(key_conf_file)) {
    std::filesystem::remove_all(key_conf_file);
    key_conf_file_exist = false;
  }

  if (!key_conf_file_exist) {
    if (!std::filesystem::exists(conf_dir)) {
      std::filesystem::create_directory(conf_dir);
    }
    save_keyboard_config(key_conf_file);
  } else {
    if (!load_keyboard_config(key_conf_file)) {
      save_keyboard_config(key_conf_file);
    }
  }

  auto gamepad_conf_file = conf_dir / "gamepad_conf.dat";
  bool gamepad_conf_file_exist = std::filesystem::exists(gamepad_conf_file);
  if (gamepad_conf_file_exist &&
      !std::filesystem::is_regular_file(gamepad_conf_file)) {
    std::filesystem::remove_all(gamepad_conf_file);
    gamepad_conf_file_exist = false;
  }

  if (!gamepad_conf_file_exist) {
    if (!std::filesystem::exists(conf_dir)) {
      std::filesystem::create_directory(conf_dir);
    }
    save_gamepad_config(gamepad_conf_file);
  } else {
    if (!load_gamepad_config(gamepad_conf_file)) {
      save_keyboard_config(gamepad_conf_file);
    }
  }
}

void save_keyboard_config() {
  std::filesystem::path application_path(GetApplicationDirectory());
  auto conf_dir = application_path / "conf";
  auto key_conf_file = conf_dir / "key_conf.dat";
  bool key_conf_file_exist = std::filesystem::exists(key_conf_file);
  if (key_conf_file_exist) {
    std::filesystem::remove_all(key_conf_file);
  }
  if (!std::filesystem::exists(conf_dir)) {
    std::filesystem::create_directory(conf_dir);
  }
  save_keyboard_config(key_conf_file);
}

void save_gamepad_config() {
  std::filesystem::path application_path(GetApplicationDirectory());
  auto conf_dir = application_path / "conf";
  auto gamepad_conf_file = conf_dir / "gamepad_conf.dat";
  bool gamepad_conf_file_exist = std::filesystem::exists(gamepad_conf_file);
  if (gamepad_conf_file_exist) {
    std::filesystem::remove_all(gamepad_conf_file);
  }
  if (!std::filesystem::exists(conf_dir)) {
    std::filesystem::create_directory(conf_dir);
  }
  save_gamepad_config(gamepad_conf_file);
}

} // namespace key_map
} // namespace c4wt