#include "hud.h"
#include "draw_text.h"
#include "ui/progress_bar.h"

void hud_draw(const GameState *game) {
  const Player *player = &game->player;
  const char *level_text = TextFormat("%d", game->player.level);
  float level_text_width = MeasureText(level_text, HP_FONT_SIZE);
  float rect_height = HP_FONT_SIZE + (HP_FONT_PADDING * 2);
  float rect_width = SCREEN_WIDTH / 8.0f;

  // XP bar - big and centered!
  float width = SCREEN_WIDTH * 0.90;
  float height = 20.0f;
  float x = (SCREEN_WIDTH / 2.0f) - (width / 2.0f);
  float y = 5.0f;
  draw_progress_bar((Vector2){x, y}, width, height, player->xp,
                    game->next_level, BLUE, LIGHTGRAY);

  // clock - center
  int minutes = (int)(game->elapsed_time / 60);
  int seconds = (int)(game->elapsed_time) % 60;
  const char *time_text = TextFormat("%.2d:%.2d", minutes, seconds);
  float time_text_width = MeasureText(time_text, HP_FONT_SIZE);
  draw_text(time_text, ((float)SCREEN_WIDTH / 2) - (time_text_width / 2),
            height * 1.1f, HP_FONT_SIZE, BLACK);

  draw_text(GAME_VERSION, 10, SCREEN_HEIGHT - 25, HP_FONT_SIZE, BLACK);
}

void hud_draw_game_over(const GameState *game) {
  const char *message = "Game Over! Press R to restart.";
  int width = MeasureText(message, HP_FONT_SIZE * 1.2);
  int x = SCREEN_WIDTH / 2 - width / 2;
  int y = SCREEN_HEIGHT / 2 - HP_FONT_SIZE;
  float padding = 10.0f;

  DrawRectangle(x - padding, y - padding, width + 2 * padding,
                HP_FONT_SIZE * 1.2 + 2 * padding, BLACK);
  draw_text(message, x, y, HP_FONT_SIZE, RED);
}

void hud_draw_level_up(const GameState *game) {
  const Player *player = &game->player;

  const char *message = "Level Up! Press R to continue.";
  const char *hp_message =
      TextFormat("HP increased to %d", player->available_hp);
  const char *accuracy_message = "Accuracy increased by 5%";
  const char *fire_rate_message = "Fire rate increased by 5%";

  int width = MeasureText(message, HP_FONT_SIZE * 1.2) + 20;
  int padding = 20;
  int line_height = HP_FONT_SIZE + padding;
  int x = SCREEN_WIDTH / 2 - width / 2;
  int y = (SCREEN_HEIGHT / 2) - (line_height * 6) / 2;

  DrawRectangle(x - padding, y - padding, width + 2 * padding, line_height * 6,
                BLACK);
  draw_text(message, x, y - padding, HP_FONT_SIZE, RED);
  draw_text(hp_message, x, y - padding + line_height, HP_FONT_SIZE, GREEN);
  draw_text(accuracy_message, x, y - padding + line_height * 2, HP_FONT_SIZE,
            GREEN);
  draw_text(fire_rate_message, x, y - padding + line_height * 3, HP_FONT_SIZE,
            GREEN);
}

void hud_draw_paused_screen(const GameState *game) {
  const char *message =
      "Game Paused. Press ESC again to resume.\nPress Q to quit";
  int width = MeasureText(message, HP_FONT_SIZE * 1.2);
  int x = SCREEN_WIDTH / 2 - width / 2;
  int y = SCREEN_HEIGHT / 2 - HP_FONT_SIZE;
  float padding = 10.0f;

  DrawRectangle(x - padding, y - padding, width + 2 * padding,
                HP_FONT_SIZE * 1.2 + 2 * padding * 4, BLACK);
  draw_text(message, x, y + padding, HP_FONT_SIZE, YELLOW);
}
