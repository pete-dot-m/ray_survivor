#include "draw_text.h"

Font global_font = {0};

void draw_text(const char *text, int x, int y, int font_size, Color color) {
  Font font_to_use =
      (global_font.texture.id > 0) ? global_font : GetFontDefault();
  Vector2 origin = {x, y};
  DrawTextEx(font_to_use, text, origin, font_size, 1, color);
}
