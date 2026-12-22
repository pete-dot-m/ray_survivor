#include "hud.h"

void hud_draw(const GameState *game) {
  DrawText(TextFormat("HP: %d\tSCORE: %d", game->player.actor.hp, game->kills),
           10, 10, HP_FONT_SIZE, HP_FONT_COLOR);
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
