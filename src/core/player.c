#include "player.h"
#include "actor.h"
#include "raylib.h"
#include "raymath.h"
#include <float.h>

static Vector2 _get_player_movement_vector() {
  bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
  bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
  bool up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
  bool down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
  Vector2 direction = {
      .x = right - left,
      .y = down - up,
  };
  direction = Vector2Normalize(direction);
  return direction;
}

static Enemy *_find_closest_enemy(GameState *game) {
  Enemy *closest_enemy = nullptr;
  Player *player = &game->player;

  float distance_to_closest_enemy = FLT_MAX;
  for (int i = 0; i < game->enemy_count; i++) {
    Enemy *enemy = &game->enemies[i];
    float distance =
        Vector2Distance(player->actor.position, enemy->actor.position);
    if (distance < distance_to_closest_enemy) {
      closest_enemy = enemy;
      ;
      distance_to_closest_enemy = distance;
    }
  }
  return closest_enemy ? closest_enemy : nullptr;
}

static void _handle_player_movement(Player *player, float delta_time) {
  Actor *actor = &player->actor;
  actor->direction = _get_player_movement_vector();
  Vector2 velocity = Vector2Scale(actor->direction, actor->speed);
  actor->position =
      Vector2Add(actor->position, Vector2Scale(velocity, delta_time));
  actor_constrain_position(actor);
}

static void _handle_player_shooting(GameState *game, float delta_time) {
  Player *player = &game->player;
  // shoot?
  Enemy *closest_enemy = _find_closest_enemy(game);
  player->last_shot_time += delta_time;

  if (closest_enemy != nullptr &&
      player->last_shot_time >= PLAYER_BASE_FIRE_INTERVAL &&
      game->projectile_count < MAX_PROJECTILES) {

    Projectile projectile = {
        .position = player->actor.position,
        .direction = Vector2Normalize(Vector2Subtract(
            closest_enemy->actor.position, player->actor.position)),
        .speed = PLAYER_PROJECTILE_SPEED,
        .radius = 5.0f,
        .color = ORANGE};

    game->projectiles[game->projectile_count] = projectile;
    game->projectile_count++;

    player->last_shot_time = 0;
  }
}

static void _handle_player_damage(GameState *game, float delta_time) {
  Player *player = &game->player;
  if (player->is_invincible) {
    player->last_hit_time += delta_time;
    float blink_phase = fmodf(player->last_hit_time, PLAYER_BLINK_PERIOD);
    player->actor.color =
        (blink_phase < PLAYER_BLINK_DUTY_CYCLE) ? PLAYER_COLOR : WHITE;

    if (player->last_hit_time >= PLAYER_INVINCIBILITY_TIME) {
      player->is_invincible = false;
      player->last_hit_time = 0;
      player->actor.color = PLAYER_COLOR;
    }
  } else {
    for (int i = 0; i < game->enemy_count; i++) {
      if (CheckCollisionCircles(
              player->actor.position, game->player.actor.radius,
              game->enemies[i].actor.position, game->enemies[i].actor.radius)) {
        player->actor.hp -= ENEMY_DAMAGE;
        player->last_hit_time = 0;
        player->is_invincible = true;
        break;
      }
    }
  }
}

void player_init(Player *player) {
  *player = (Player){
      .actor = {.position = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f},
                .speed = PLAYER_SPEED,
                .radius = PLAYER_RADIUS,
                .color = BLUE,
                .hp = PLAYER_INITIAL_HP},
      .last_hit_time = 0.0f,
      .last_shot_time = 0.0f,
      .is_invincible = false};
}

void player_update(GameState *game, float delta_time) {
  Player *player = &game->player;

  _handle_player_damage(game, delta_time);
  _handle_player_movement(player, delta_time);
  _handle_player_shooting(game, delta_time);
}

void player_draw(const Player *player) { actor_draw(&player->actor); }
