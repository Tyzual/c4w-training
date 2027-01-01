#include "key_map/key_map.h"

#include "game_play/core/playground.h"
#include "state_machine/game_state.h"

#include "raylib.h"

#include <filesystem>
#include <fstream>

namespace c4wt {
namespace key_map {

static float key_pressed_duration = 0;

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

} // namespace key_map
} // namespace c4wt