#include "hud.h"

void hud_draw(const GameState *game) {
  const char *hp_text = TextFormat("%d", game->player.actor.hp);
  float hp_text_width = MeasureText(hp_text, HP_FONT_SIZE);
  const char *xp_text = TextFormat("%d", game->player.xp);
  float xp_text_width = MeasureText(xp_text, HP_FONT_SIZE);
  float rect_height = HP_FONT_SIZE + (HP_FONT_PADDING * 2);
  float rect_width = SCREEN_WIDTH / 8.0f;

  // health bar - left side
  DrawRectangleLines(HP_FONT_PADDING, HP_FONT_PADDING, rect_width, rect_height,
                     BLACK);
  float hp_bar =
      ((rect_width - 2) * ((float)game->player.actor.hp / PLAYER_INITIAL_HP));
  DrawRectangle(HP_FONT_PADDING + 1, HP_FONT_PADDING + 1, hp_bar,
                rect_height - 2, RED);
  DrawText(hp_text, HP_FONT_PADDING + (rect_width / 2) - (hp_text_width / 2),
           HP_FONT_PADDING * 2, HP_FONT_SIZE, BLACK);

  // XP bar - right side
  DrawRectangleLines(SCREEN_WIDTH - rect_width - HP_FONT_PADDING,
                     HP_FONT_PADDING, rect_width, rect_height, BLACK);
  float xp_bar =
      ((rect_width - 2) * ((float)game->player.xp / game->next_level));
  DrawRectangle(SCREEN_WIDTH - rect_width - HP_FONT_PADDING + 1,
                HP_FONT_PADDING + 1, xp_bar, rect_height - 2, BLUE);
  DrawText(xp_text,
           SCREEN_WIDTH - rect_width - HP_FONT_PADDING + (rect_width / 2) -
               (xp_text_width / 2),
           HP_FONT_PADDING * 2, HP_FONT_SIZE, BLACK);

  DrawText(GAME_VERSION, 10, SCREEN_HEIGHT - 25, 16, GRAY);
  TraceLog(LOG_INFO, GAME_VERSION);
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
