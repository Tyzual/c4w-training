#include "main_screen/render.h"

#include <string>

#include "constant/constant.h"
#include "util/render_cjk.h"

#include "raylib.h"

namespace c4wt {
namespace main_screen {

const std::u8string title{u8"欢迎使用 c4w 训练程序\n祝你早日成为 c4w 大尸"};
constexpr float title_size = 80;
constexpr uint32_t title_offset_x = 300;
constexpr uint32_t title_offset_y = 50;
constexpr Rectangle title_rect{constant::SCREEN_WIDTH / 2 - title_offset_x,
                               title_offset_y, 2 * title_offset_x,
                               title_offset_y * 4};

const std::u8string start_text{u8"开始训练"};
constexpr float start_size = 55;
constexpr float padding = 5;
constexpr uint32_t start_offset_x = 80;
constexpr uint32_t start_offset_width = 60;
constexpr Rectangle start_rect{constant::SCREEN_WIDTH / 2 - start_offset_x,
                               constant::SCREEN_HEIGHT / 2, 2 * start_offset_x,
                               start_offset_width};

Rectangle start_btn_rect{start_rect.x - padding * 2, start_rect.y - padding,
                         start_rect.width + 2 * padding,
                         start_rect.height + 2 * padding};

const std::u8string conf_text{u8"键位设置"};
constexpr Rectangle conf_rect{constant::SCREEN_WIDTH / 2 - start_offset_x,
                              constant::SCREEN_HEIGHT / 2 +
                                  start_offset_width * 1.5,
                              2 * start_offset_x, start_offset_width};

Rectangle conf_btn_rect{conf_rect.x - padding * 2, conf_rect.y - padding,
                        conf_rect.width + 2 * padding,
                        conf_rect.height + 2 * padding};

void render() {
  BeginDrawing();

  util::font_handle title_handle;
  util::font_handle start_btn_handle;
  util::font_handle conf_btn_handle;
  {
    ClearBackground(RAYWHITE);
    title_handle = util::draw_cjk(title, title_rect, title_size, 0, BLACK);
    start_btn_handle =
        util::draw_cjk(start_text, start_rect, start_size, 0, BLACK);
    DrawRectangleLinesEx(start_btn_rect, 2, BLACK);

    conf_btn_handle =
        util::draw_cjk(conf_text, conf_rect, start_size, 0, BLACK);
    DrawRectangleLinesEx(conf_btn_rect, 2, BLACK);
  }
  EndDrawing();
}
} // namespace main_screen
} // namespace c4wt