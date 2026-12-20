#include "main_screen/render.h"

#include <mutex>
#include <string>

#include "constant/constant.h"
#include "util/render_cjk.h"

#include "raylib.h"

namespace c4wt {
namespace main_screen {

const std::array<data_item, static_cast<size_t>(button_idx::MAX)> &get_data() {
  static std::array<data_item, static_cast<size_t>(button_idx::MAX)> data;
  static std::once_flag _once_flag;
  std::call_once(_once_flag, [&] {
    constexpr uint32_t start_offset_x = 150;
    constexpr uint32_t width = 60;
    Rectangle rect{constant::SCREEN_WIDTH / 2 - start_offset_x,
                   constant::SCREEN_HEIGHT / 2, 2 * start_offset_x, width};
    constexpr float padding_y = 5;
    std::array<std::u8string, static_cast<size_t>(button_idx::MAX)> labels{
        u8"随便练练", u8"搭中间", u8"搭两边", u8"键位设置"};
    for (auto i = 0z; i < static_cast<size_t>(button_idx::MAX); ++i) {
      data[i].label = std::move(labels[i]);
      data[i].rect = rect;
      rect.y += width + padding_y;
    }
  });
  return data;
}

const std::u8string title{u8"欢迎使用 C4W 练习程序\n祝你早日成为 C4W 大尸"};
constexpr float title_size = 80;
constexpr uint32_t title_offset_x = 300;
constexpr uint32_t title_offset_y = 50;
constexpr Rectangle title_rect{constant::SCREEN_WIDTH / 2 - title_offset_x,
                               title_offset_y, 2 * title_offset_x,
                               title_offset_y * 4};

size_t active_button = 0;

constexpr float button_size = 55;
void render() {
  BeginDrawing();

  util::font_handle title_handle;
  std::array<util::font_handle, static_cast<size_t>(button_idx::MAX)>
      font_handles;
  util::font_handle active_marker_handle;
  {
    ClearBackground(RAYWHITE);
    title_handle = util::draw_cjk(title, title_rect, title_size, 0, BLACK);

    const auto &data = get_data();
    for (auto i = 0z; i < data.size(); ++i) {
      const auto &item = data[i];
      font_handles[i] =
          util::draw_cjk(item.label, item.rect, button_size, 0, BLACK);
      if (active_button == i) {
        auto marker_rect = item.rect;
        marker_rect.x -= 40;
        active_marker_handle =
            util::draw_cjk(u8">", marker_rect, button_size, 0, BLACK);
      }
    }
  }
  EndDrawing();
}
} // namespace main_screen
} // namespace c4wt