#include "hud.h"

void hud_draw(const GameState *game) {
  const char *hp_text = TextFormat("%d", game->player.actor.hp);
  float text_width = MeasureText(hp_text, HP_FONT_SIZE);
  float height = HP_FONT_SIZE + (HP_FONT_PADDING * 2);
  float width = SCREEN_WIDTH / 8.0f;
  DrawRectangleLines(HP_FONT_PADDING, HP_FONT_PADDING, width, height, BLACK);
  float hp_width =
      ((width - 2) * ((float)game->player.actor.hp / PLAYER_INITIAL_HP));
  DrawRectangle(HP_FONT_PADDING + 1, HP_FONT_PADDING + 1, hp_width, height - 2,
                RED);
  DrawText(hp_text, HP_FONT_PADDING + (width / 2) - (text_width / 2),
           HP_FONT_PADDING * 2, HP_FONT_SIZE, BLACK);
}

void hud_draw_game_over() {
  const char *message = "Game Over! Press R to restart.";
  int width = MeasureText(message, HP_FONT_SIZE * 1.2);
  int x = SCREEN_WIDTH / 2 - width / 2;
  int y = SCREEN_HEIGHT / 2 - HP_FONT_SIZE;
  float padding = 10.0f;

  DrawRectangle(x - padding, y - padding, width + 2 * padding,
                HP_FONT_SIZE * 1.2 + 2 * padding, BLACK);
  DrawText(message, x, y, HP_FONT_SIZE * 1.2, RED);
}
