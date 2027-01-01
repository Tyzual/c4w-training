#include "key_config/key_config.h"

#include "constant/constant.h"
#include "key_map/key_map.h"
#include "state_machine/game_state.h"
#include "util/gamepad.h"
#include "util/render_cjk.h"

#include "raylib.h"

#include <mutex>
#include <string>

namespace c4wt {
namespace key_config {

struct render_data_item {
  std::u8string label;
  Rectangle rect;
};

constexpr int32_t button_invalid = 1024;
constexpr int32_t button_finish = 1025;
constexpr int32_t gamepad_button_offset = 2 << 11;
static int32_t active_button = button_invalid;
static bool wait_input = false;
auto current_keyboard_map = key_map::keyboard;
auto current_gamepad_map = key_map::gamepad_map;

void init() {
  active_button = button_invalid;
  current_keyboard_map = key_map::keyboard;
  current_gamepad_map = key_map::gamepad_map;
}

static const auto &get_keyboard_render_data() {
  static std::array<render_data_item, static_cast<size_t>(key_map::key::MAX)>
      render_data;
  static std::once_flag _once_flag;
  std::call_once(_once_flag, [&] {
    std::array<std::u8string, static_cast<size_t>(key_map::key::MAX)> label{
        u8"左移",       u8"右移", u8"软降", u8"硬降", u8"顺时针旋转",
        u8"逆时针旋转", u8"锁定", u8"重置", u8"返回"};
    Vector2 top_left{constant::SCREEN_WIDTH * 0.2,
                     constant::SCREEN_HEIGHT * 0.2};
    constexpr float padding_y = 20;
    constexpr float width = 250;
    constexpr float height = 40;
    for (uint32_t i = 0; i < render_data.size(); ++i) {
      auto &data_item = render_data[i];
      data_item.label = std::move(label[i]);
      data_item.rect.x = top_left.x;
      data_item.rect.y = top_left.y;
      data_item.rect.height = height;
      data_item.rect.width = width;
      top_left.y += height + padding_y;
    }
  });
  return render_data;
}

static const auto &get_gamepad_render_data() {
  static std::array<render_data_item,
                    static_cast<size_t>(key_map::gamepad::MAX)>
      render_data;
  static std::once_flag _once_flag;
  std::call_once(_once_flag, [&] {
    std::array<std::u8string, static_cast<size_t>(key_map::gamepad::MAX)> label{
        u8"顺时针旋转", u8"逆时针旋转", u8"硬降", u8"锁定", u8"重置"};
    Vector2 top_left{constant::SCREEN_WIDTH * 0.6,
                     constant::SCREEN_HEIGHT * 0.2};
    constexpr float padding_y = 20;
    constexpr float width = 250;
    constexpr float height = 40;
    for (uint32_t i = 0; i < render_data.size(); ++i) {
      auto &data_item = render_data[i];
      data_item.label = std::move(label[i]);
      data_item.rect.x = top_left.x;
      data_item.rect.y = top_left.y;
      data_item.rect.height = height;
      data_item.rect.width = width;
      top_left.y += height + padding_y;
    }
  });
  return render_data;
}

static inline bool is_active_button_gamepad() {
  return active_button >= gamepad_button_offset;
}

static inline int
gamepad_button_idx_to_active_button_idx(int gamepad_button_idx) {
  return gamepad_button_idx + gamepad_button_offset;
}

static inline int
active_button_idx_to_gamepad_button_idx(int active_button_idx) {
  return active_button - gamepad_button_offset;
}

constexpr Rectangle finish_button_pos{constant::SCREEN_WIDTH * 0.5 - 50,
                                      constant::SCREEN_HEIGHT - 100, 500, 50};
const std::u8string return_button_label{u8"完成"};

template <typename FONT_HANDLES>
static void render_title(FONT_HANDLES &font_handles) {
  Rectangle rect{constant::SCREEN_WIDTH * 0.2,
                 constant::SCREEN_HEIGHT * 0.2 - 80, 300, 50};
  font_handles[0] = util::draw_cjk(u8"键鼠：", rect, 50, 0, BLACK);
  if (IsGamepadAvailable(key_map::gamepad_idx)) {
    rect.x = constant::SCREEN_WIDTH * 0.6;
    font_handles[1] = util::draw_cjk(u8"手柄：", rect, 50, 0, BLACK);
    rect.y += 50;
    rect.width += 150;
    font_handles[2] =
        util::draw_cjk(u8"XBOX键位，A确定，B返回固定不可用，其它键位可自定义",
                       rect, 20, 0, BLACK);
  }
}

constexpr float font_size = 40;
constexpr float key_offset_x = 150;
constexpr float active_marker_offset = 40;

template <typename FONT_HANDLES>
static void render_keyboard_cfg(FONT_HANDLES &font_handles,
                                util::font_handle &active_marker_font_handle) {
  const auto &render_data = get_keyboard_render_data();
  for (auto i = 0z; i < render_data.size(); ++i) {
    const auto &render_item = render_data[i];
    if (active_button == i) {
      auto marker_rect = render_item.rect;
      marker_rect.x -= active_marker_offset;
      active_marker_font_handle =
          util::draw_cjk(u8">", marker_rect, font_size, 0, BLACK);
    }
    font_handles[i * 2] = util::draw_cjk(render_item.label, render_item.rect,
                                         font_size, 0, BLACK);
    auto key_rect = render_item.rect;
    key_rect.x += key_offset_x;
    key_rect.width -= key_offset_x;
    if (active_button == i && wait_input) {
      font_handles[i * 2 + 1] =
          util::draw_cjk(u8"_", key_rect, font_size, 0, BLACK);
    } else {
      std::u8string key;
      const char *key_name = GetKeyName(current_keyboard_map[i]);
      if (!key_name) {
        if (current_keyboard_map[i] == KEY_SPACE) {
          key = u8"SPACE";
        } else {
          key = u8"???";
        }
      } else {
        key = std::u8string(
            reinterpret_cast<const char8_t *>(TextToUpper(key_name)));
      }
      font_handles[i * 2 + 1] =
          util::draw_cjk(key, key_rect, font_size, 0, BLACK);
    }
  }
}

template <typename FONT_HANDLES>
static void render_gamepad_cfg(FONT_HANDLES &font_handles,
                               util::font_handle &active_marker_font_handle) {
  const auto &render_data = get_gamepad_render_data();
  for (auto i = 0z; i < render_data.size(); ++i) {
    const auto &render_item = render_data[i];
    if (active_button == gamepad_button_idx_to_active_button_idx(i)) {
      auto marker_rect = render_item.rect;
      marker_rect.x -= active_marker_offset;
      active_marker_font_handle =
          util::draw_cjk(u8">", marker_rect, font_size, 0, BLACK);
    }
    font_handles[i * 2] = util::draw_cjk(render_item.label, render_item.rect,
                                         font_size, 0, BLACK);
    auto key_rect = render_item.rect;
    key_rect.x += key_offset_x;
    key_rect.width -= key_offset_x;
    if (active_button == gamepad_button_idx_to_active_button_idx(i) &&
        wait_input) {
      font_handles[i * 2 + 1] =
          util::draw_cjk(u8"_", key_rect, font_size, 0, BLACK);
    } else {
      std::u8string key{util::gamepad::get_button_name(current_gamepad_map[i])};
      font_handles[i * 2 + 1] =
          util::draw_cjk(key, key_rect, font_size, 0, BLACK);
    }
  }
}

template <typename FONT_HANDLE>
static void render_return_button(FONT_HANDLE &font_handle,
                                 util::font_handle &active_marker_font_handle) {
  if (active_button == button_finish) {
    auto marker_rect = finish_button_pos;
    marker_rect.x -= 40;
    active_marker_font_handle =
        util::draw_cjk(u8">", marker_rect, 40, 0, BLACK);
  }
  font_handle =
      util::draw_cjk(return_button_label, finish_button_pos, 40, 0, BLACK);
}

void render() {
  std::array<util::font_handle, 3> title_font_handles{};
  std::array<util::font_handle, static_cast<size_t>(key_map::key::MAX) * 2>
      keyboard_font_handles{};
  std::array<util::font_handle, static_cast<size_t>(key_map::gamepad::MAX) * 2>
      gamepad_font_handles{};
  util::font_handle return_button_font_handle;
  util::font_handle active_marker_font_handle;

  BeginDrawing();
  {
    ClearBackground(RAYWHITE);
    render_title(title_font_handles);
    render_keyboard_cfg(keyboard_font_handles, active_marker_font_handle);
    if (IsGamepadAvailable(key_map::gamepad_idx)) {
      render_gamepad_cfg(gamepad_font_handles, active_marker_font_handle);
    }
    render_return_button(return_button_font_handle, active_marker_font_handle);
  }
  EndDrawing();
}

static void handle_keyboard() {
  auto mouse_pos = GetMousePosition();
  auto mouse_delta = GetMouseDelta();
  auto mouse_moved = mouse_delta.x > 1 || mouse_delta.y > 1;
  auto is_btn_release = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
  if (!wait_input) {
    const auto &render_data = get_keyboard_render_data();
    bool collision_detected = false;
    for (auto i = 0z; i < render_data.size(); ++i) {
      const auto &rect = render_data[i].rect;
      if (CheckCollisionPointRec(mouse_pos, rect)) {
        if (mouse_moved) {
          active_button = i;
          collision_detected = true;
        }
        if (is_btn_release) {
          wait_input = true;
        }
        break;
      }
    }
    if (CheckCollisionPointRec(mouse_pos, finish_button_pos)) {
      if (mouse_moved) {
        active_button = button_finish;
        collision_detected = true;
      }
      if (is_btn_release) {
        key_map::keyboard = current_keyboard_map;
        key_map::save_keyboard_config();
        game_state::change_to_main_screen();
      }
    }
    if (mouse_moved && !collision_detected) {
      active_button = button_invalid;
    }

    auto key = GetKeyPressed();
    if (key == KEY_UP || key == KEY_W) {
      if (active_button == button_invalid ||
          active_button == static_cast<int32_t>(key_map::key::move_left)) {
        active_button = button_finish;
      } else if (active_button == button_finish) {
        active_button = static_cast<int32_t>(key_map::key::MAX) - 1;
      } else {
        --active_button;
      }
    }

    if (key == KEY_DOWN || key == current_keyboard_map[static_cast<size_t>(
                                      key_map::key::move_down)]) {
      if (active_button == button_invalid || active_button == button_finish) {
        active_button = static_cast<int32_t>(key_map::key::move_left);
      } else if (active_button == static_cast<int32_t>(key_map::key::MAX) - 1) {
        active_button = button_finish;
      } else {
        ++active_button;
      }
    }

    if (key == KEY_ENTER || key == current_keyboard_map[static_cast<size_t>(
                                       key_map::key::move_bottom)]) {
      if (active_button != button_invalid &&
          active_button != static_cast<int32_t>(key_map::key::MAX)) {
        if (active_button != button_finish) {
          wait_input = true;
        } else {
          key_map::keyboard = current_keyboard_map;
          key_map::save_keyboard_config();
          game_state::change_to_main_screen();
        }
      }
    }

    if (key == KEY_ESCAPE ||
        key == current_keyboard_map[static_cast<size_t>(key_map::key::ret)]) {
      game_state::change_to_main_screen();
    }
  } else {
    if (auto key = GetKeyPressed(); key != 0) {
      wait_input = false;
      if (key != KEY_ESCAPE) {
        if (active_button < static_cast<int32_t>(key_map::key::MAX)) {
          current_keyboard_map[active_button] = key;
        }
      }
    }
  }
}

static void handle_gamepad() {
  if (!wait_input) {
    if (IsGamepadButtonPressed(key_map::gamepad_idx,
                               GAMEPAD_BUTTON_LEFT_FACE_UP) ||
        util::gamepad::is_left_stick_move_up_once()) {
      if ((active_button != button_finish && !is_active_button_gamepad()) ||
          active_button ==
              gamepad_button_idx_to_active_button_idx(
                  static_cast<int32_t>(key_map::gamepad::rotate_clock_wise))) {
        active_button = button_finish;
      } else if (active_button == button_finish) {
        active_button = gamepad_button_idx_to_active_button_idx(
            static_cast<int32_t>(key_map::gamepad::MAX) - 1);
      } else {
        --active_button;
      }
    }

    if (IsGamepadButtonPressed(key_map::gamepad_idx,
                               GAMEPAD_BUTTON_LEFT_FACE_DOWN) ||
        util::gamepad::is_left_stick_move_down_once()) {
      if (!is_active_button_gamepad() || active_button == button_finish) {
        active_button = gamepad_button_idx_to_active_button_idx(
            static_cast<int32_t>(key_map::gamepad::rotate_clock_wise));
      } else if (active_button ==
                 gamepad_button_idx_to_active_button_idx(
                     static_cast<int32_t>(key_map::gamepad::MAX) - 1)) {
        active_button = button_finish;
      } else {
        ++active_button;
      }
    }

    if (IsGamepadButtonPressed(key_map::gamepad_idx,
                               GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) {
      if (is_active_button_gamepad() &&
          active_button != gamepad_button_idx_to_active_button_idx(
                               static_cast<int32_t>(key_map::gamepad::MAX))) {
        wait_input = true;
      }
      if (active_button == button_finish) {
        key_map::gamepad_map = current_gamepad_map;
        key_map::save_gamepad_config();
        game_state::change_to_main_screen();
      }
    }

    if (IsGamepadButtonPressed(key_map::gamepad_idx,
                               GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) {
      game_state::change_to_main_screen();
    }
  } else {
    if (auto key = GetGamepadButtonPressed(); key != 0) {
      if (key != GAMEPAD_BUTTON_RIGHT_FACE_DOWN &&
          key != GAMEPAD_BUTTON_RIGHT_FACE_RIGHT) {
        wait_input = false;
        if (is_active_button_gamepad()) {
          if (active_button <
              gamepad_button_idx_to_active_button_idx(
                  static_cast<int32_t>(key_map::gamepad::MAX))) {
            current_gamepad_map[active_button_idx_to_gamepad_button_idx(
                active_button)] = key;
          }
        }
      }
    }
  }
}

void handle_input() {
  handle_keyboard();
  if (IsGamepadAvailable(key_map::gamepad_idx)) {
    handle_gamepad();
  }
}
} // namespace key_config
} // namespace c4wt
