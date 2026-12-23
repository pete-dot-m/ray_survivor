#include "hud.h"

void hud_draw(const GameState *game) {
  const char *hp_text = TextFormat("%d", game->player.actor.hp);
  float hp_text_width = MeasureText(hp_text, HP_FONT_SIZE);
  const char *level_text = TextFormat("%d", game->player.level);
  float level_text_width = MeasureText(level_text, HP_FONT_SIZE);
  float rect_height = HP_FONT_SIZE + (HP_FONT_PADDING * 2);
  float rect_width = SCREEN_WIDTH / 8.0f;

  // health bar - left side
  DrawRectangleLines(HP_FONT_PADDING, HP_FONT_PADDING, rect_width, rect_height,
                     BLACK);
  float hp_bar = ((rect_width - 2) *
                  ((float)game->player.actor.hp / game->player.available_hp));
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
  DrawText(level_text,
           SCREEN_WIDTH - rect_width - HP_FONT_PADDING + (rect_width / 2) -
               (level_text_width / 2),
           HP_FONT_PADDING * 2, HP_FONT_SIZE, BLACK);

  DrawText(GAME_VERSION, 10, SCREEN_HEIGHT - 25, 16, BLACK);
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

void hud_draw_level_up(const GameState *game) {
  const Player *player = &game->player;

  const char *message = "Level Up! Press R to continue.";
  const char *hp_message =
      TextFormat("HP increased to %d", player->available_hp);
  const char *accuracy_message = "Accuracy increased by 5%";
  const char *fire_rate_message = "Fire rate increased by 5%";

  int width = MeasureText(message, HP_FONT_SIZE * 1.2);
  int x = SCREEN_WIDTH / 2 - width / 2;
  int y = SCREEN_HEIGHT / 2 - HP_FONT_SIZE;
  float padding = 10.0f;

  DrawRectangle(x - padding, y - padding, width + 2 * padding,
                (HP_FONT_SIZE * 1.2 + 2 * padding) * 4, BLACK);
  DrawText(message, x, y, HP_FONT_SIZE * 1.2, RED);
  DrawText(hp_message, x, y + HP_FONT_SIZE * 1.2 + padding * 1, HP_FONT_SIZE,
           GREEN);
  DrawText(accuracy_message, x, y + HP_FONT_SIZE * 1.2 + padding * 2,
           HP_FONT_SIZE, GREEN);
  DrawText(fire_rate_message, x, y + HP_FONT_SIZE * 1.2 + padding * 3,
           HP_FONT_SIZE, GREEN);
}
