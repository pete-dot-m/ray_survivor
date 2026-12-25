#include "player.h"
#include "actor.h"
#include "raylib.h"
#include "raymath.h"
#include "ui/progress_bar.h"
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

static Vector2 _apply_spread(Vector2 direction, float spread) {
  float random = (float)GetRandomValue(-10000, 10000) / 10000.0f;
  float angle = random * spread * DEG2RAD;

  return Vector2Rotate(direction, angle);
}

static void _handle_player_shooting(GameState *game, float delta_time) {
  Player *player = &game->player;
  // shoot?
  Enemy *closest_enemy = _find_closest_enemy(game);
  player->last_shot_time += delta_time;

  if (closest_enemy != nullptr &&
      player->last_shot_time >= player->fire_interval &&
      game->projectile_count < MAX_PROJECTILES) {

    Vector2 aim = Vector2Normalize(
        Vector2Subtract(closest_enemy->actor.position, player->actor.position));
    float spread = MAX_PROJECTILE_SPREAD * (1.0f - player->accuracy);
    aim = _apply_spread(aim, spread);

    Projectile projectile = {.position = player->actor.position,
                             .direction = aim,
                             .base_damage = PROJECTILE_BASE_DAMAGE,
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

static void _handle_player_items(GameState *game) {
  Player *player = &game->player;
  for (int i = 0; i < game->item_count; i++) {
    Item *item = &game->items[i];
    if (CheckCollisionCircles(player->actor.position, player->actor.radius,
                              item->position, item->radius + 10)) {
      switch (item->type) {
      case ITEM_XP:
        player->xp += item->value;
        item->lifetime = 0;
        break;
      default:
        break;
      }
    }
  }
}

static void _handle_player_level_up(GameState *game, float delta_time) {
  Player *player = &game->player;
  if (player->xp >= game->next_level) {
    player->level++;
    player->actor.hp =
        PLAYER_INITIAL_HP + (player->level * PLAYER_HP_MULTIPLIER);
    player->available_hp = player->actor.hp;

    // increase accuracy by 5% each level up
    player->accuracy += 0.05f;

    // increase fire rate by 5% each level up (decrease fire interval)
    player->fire_interval *= 0.95f;

    player->xp = 0;
    game->next_level *= XP_LEVEL_MULTIPLIER;
    game->phase = GAME_LEVEL_UP;
  }
}

void player_init(Player *player) {
  *player = (Player){
      .actor = {.position = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f},
                .speed = PLAYER_SPEED,
                .radius = PLAYER_RADIUS,
                .color = BLUE,
                .hp = PLAYER_INITIAL_HP},
      .available_hp = PLAYER_INITIAL_HP,
      .last_hit_time = 0.0f,
      .last_shot_time = 0.0f,
      .fire_interval = PLAYER_BASE_FIRE_INTERVAL,
      .is_invincible = false,
      .accuracy = 0.0f,
      .level = 1,
      .level_up_xp = INITIAL_XP_LEVEL,
      .xp = 0,
      .gold = 0};
}

void player_update(GameState *game, float delta_time) {
  Player *player = &game->player;

  _handle_player_level_up(game, delta_time);
  _handle_player_damage(game, delta_time);
  _handle_player_items(game);
  _handle_player_movement(player, delta_time);
  _handle_player_shooting(game, delta_time);
}

void player_draw(const Player *player) {
  actor_draw(&player->actor);
  float bar_width = 40.0f;
  float x = player->actor.position.x - (bar_width / 2.0f);
  float y = player->actor.position.y + player->actor.radius + 2;
  draw_progress_bar((Vector2){x, y}, 40.0f, 10.0f, player->actor.hp,
                    player->available_hp, RED, GRAY);
}
