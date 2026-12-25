#include "enemy.h"
#include "../config.h"
#include "actor.h"
#include "core/damage_indicator.h"
#include "raymath.h"
#include "ui/progress_bar.h"
#include <limits.h>

static Vector2 _get_enemy_direction(const Enemy *enemy, const Player *player) {
  Vector2 direction =
      Vector2Subtract(player->actor.position, enemy->actor.position);

  return Vector2Normalize(direction);
}

static void _update_spawning(GameState *game, float delta_time) {
  if (game->enemy_count >= MAX_ENEMIES) {
    return;
  }
  game->enemy_spawn_timer += delta_time;
  if (game->enemy_spawn_timer >= ENEMY_SPAWN_INTERVAL) {
    game->enemy_spawn_timer = 0;
    enemy_spawn(game);
  }
}

static void _move_enemies(GameState *game, float delta_time) {
  for (int i = 0; i < game->enemy_count; i++) {
    Enemy *enemy = &game->enemies[i];
    enemy->actor.direction = _get_enemy_direction(enemy, &game->player);
    Vector2 velocity = Vector2Scale(enemy->actor.direction, enemy->actor.speed);

    enemy->actor.position =
        Vector2Add(enemy->actor.position, Vector2Scale(velocity, delta_time));
  }
}

static void _separate_enemies(GameState *game) {
  for (int i = 0; i < game->enemy_count; i++) {
    for (int j = i + 1; j < game->enemy_count; j++) {
      // check for collisions with other enemies
      Actor *this_enemy = &game->enemies[i].actor;
      Actor *that_enemy = &game->enemies[j].actor;

      if (CheckCollisionCircles(this_enemy->position, this_enemy->radius,
                                that_enemy->position, that_enemy->radius)) {
        // simple collision response: move the enemies apart
        Vector2 direction =
            Vector2Subtract(this_enemy->position, that_enemy->position);
        direction = Vector2Normalize(direction);
        float overlap =
            (this_enemy->radius + that_enemy->radius -
             Vector2Distance(this_enemy->position, that_enemy->position));
        this_enemy->position =
            Vector2Add(this_enemy->position, Vector2Scale(direction, overlap));
        that_enemy->position = Vector2Subtract(
            that_enemy->position, Vector2Scale(direction, overlap));
      }
    }
  }
}

static void _constrain_enemies(GameState *game) {
  for (int i = 0; i < game->enemy_count; i++) {
    Vector2 *position = &game->enemies[i].actor.position;
    float radius = game->enemies[i].actor.radius;

    if (position->x - radius < 0)
      position->x = radius;
    if (position->x + radius > SCREEN_WIDTH)
      position->x = SCREEN_WIDTH - radius;

    if (position->y - radius < 0)
      position->y = radius;
    if (position->y + radius > SCREEN_HEIGHT)
      position->y = SCREEN_HEIGHT - radius;
  }
}

static void _cull_dead(GameState *game, float delta_time) {
  for (int i = 0; i < game->enemy_count; i++) {
    Enemy *enemy = &game->enemies[i];

    Actor *actor = &enemy->actor;
    actor_update(actor, delta_time);

    if (enemy->actor.hp <= 0) {
      game->kills++;

      // TODO: drop xp
      Item item = {.type = ITEM_XP,
                   .position = enemy->actor.position,
                   .value = enemy->xp_reward,
                   .lifetime = INT_MAX};
      game->items[game->item_count] = item;
      game->item_count++;

      game->enemies[i] = game->enemies[game->enemy_count - 1];
      game->enemy_count--;
      i--; // stay on the same index to check the swapped enemy
    }
  }
}

void enemies_update(GameState *game, float delta_time) {
  _cull_dead(game, delta_time);
  _update_spawning(game, delta_time);
  _move_enemies(game, delta_time);
  _separate_enemies(game);
  _constrain_enemies(game);
}

void enemies_draw(const GameState *game) {
  for (int i = 0; i < game->enemy_count; i++) {
    const Actor *actor = &game->enemies[i].actor;
    actor_draw(actor);
  }
}

void enemy_damage(Enemy *enemy, int damage) {
  enemy->actor.hp -= damage;
  Vector2 position = {.x = enemy->actor.position.x - (HP_FONT_SIZE / 2.0f),
                      .y = enemy->actor.position.y - enemy->actor.radius};
  damage_indicator_init(&enemy->actor.damage_indicator, position, damage);
}

bool enemy_spawn(GameState *game) {
  Enemy enemy = {.actor = {.position = {0, 0},
                           .speed = ENEMY_SPEED,
                           .radius = ENEMY_RADIUS,
                           .color = ENEMY_COLOR,
                           .hp = ENEMY_INITIAL_HP},
                 .damage = ENEMY_DAMAGE,
                 .xp_reward = ENEMY_XP_REWARD};

  Vector2 *position = &enemy.actor.position;
  float radius = enemy.actor.radius;
  int wall = GetRandomValue(0, 3);
  switch (wall) {
  case 0: // top wall
    position->x = GetRandomValue(radius, SCREEN_WIDTH);
    position->y = -radius;
    break;
  case 1: // right wall
    position->x = SCREEN_WIDTH + radius;
    position->y = GetRandomValue(radius, SCREEN_HEIGHT);
    break;
  case 2: // bottom wall
    position->x = GetRandomValue(radius, SCREEN_WIDTH);
    position->y = SCREEN_HEIGHT + radius;
    break;
  case 3: // left wall
  default:
    position->x = -radius;
    position->y = GetRandomValue(radius, SCREEN_HEIGHT);
    break;
  }

  // only let an enemy spawn if it's not too close
  if (Vector2Distance(enemy.actor.position, game->player.actor.position) >=
      ENEMY_MIN_SPAWN_DISTANCE) {
    game->enemies[game->enemy_count] = enemy;
    game->enemy_count++;
    return true;
  }

  return false;
}
