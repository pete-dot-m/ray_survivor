#include "game.h"
#include "core/enemy.h"
#include "core/item.h"
#include "core/player.h"
#include "core/projectile.h"
#include "ui/hud.h"

static void _update_playing(GameState *game, float delta_time) {
  game->elapsed_time += delta_time;

  player_update(game, delta_time);
  // weapon_update(game, delta_time);
  enemies_update(game, delta_time);
  items_update(game, delta_time);
  projectiles_update(game, delta_time);

  if (game->player.actor.hp <= 0) {
    game->phase = GAME_OVER;
  }
}

static void _update_level_up(GameState *game, float delta_time) {
  game->elapsed_time += delta_time;
}

void game_reset(GameState *game) {
  *game = (GameState){0};

  game->phase = GAME_PLAYING;
  game->next_level = INITIAL_XP_LEVEL;

  player_init(&game->player);
  enemy_spawn(game);
}

void game_update(GameState *game, float delta_time) {
  switch (game->phase) {
  case GAME_PLAYING:
    if (IsKeyPressed(KEY_ESCAPE)) {
      game->phase = GAME_PAUSED;
    }
    _update_playing(game, delta_time);
    break;

  case GAME_PAUSED:
    if (IsKeyPressed(KEY_ESCAPE)) {
      game->phase = GAME_PLAYING;
    }
    if (IsKeyPressed(KEY_Q)) {
      game->phase = GAME_QUIT;
    }
    break;

  case GAME_OVER:
    if (IsKeyPressed(KEY_R)) {
      game_reset(game);
    }
    break;

  case GAME_LEVEL_UP:
    if (IsKeyPressed(KEY_R)) {
      game->phase = GAME_PLAYING;
    }
    break;

  default:
    break;
  }
}

void game_draw(const GameState *game) {
  enemies_draw(game);
  player_draw(&game->player);
  items_draw(game);
  projectiles_draw(game);
  hud_draw(game);

  switch (game->phase) {
  case GAME_PAUSED:
    hud_draw_paused_screen(game);
    break;
  case GAME_LEVEL_UP:
    hud_draw_level_up(game);
    break;
  case GAME_OVER:
    hud_draw_game_over(game);
    break;
  default:
    break;
  }
}
