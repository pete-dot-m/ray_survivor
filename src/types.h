#pragma once

#include "config.h"
#include "raylib.h"

typedef struct Weapon {
  float fire_interval;
  float cooldown;
  float projectile_speed;
  int projectile_limit;
  int damage;
} Weapon;

typedef struct Projectile {
  Vector2 position;
  Vector2 direction;
  float speed;
  float radius;
  Color color;
  int base_damage;
} Projectile;

typedef struct DamageIndicator {
  Vector2 position;
  float age;
  float duration;
  float rate;
  float distance;
  int value;
} DamageIndicator;

typedef enum {
  ITEM_XP,
  ITEM_HEALTH,
  ITEM_COIN,
} ItemType;

typedef struct Item {
  ItemType type;
  Vector2 position;
  int value;
  float radius;
  float lifetime;
} Item;

typedef struct Actor {
  Vector2 position;
  Vector2 direction;
  float speed;
  float radius;
  Color color;
  int hp;
  DamageIndicator damage_indicator;
} Actor;

typedef struct Player {
  Actor actor;
  float last_hit_time;
  float last_shot_time;
  float fire_interval;
  bool is_invincible;
  float accuracy;
  float xp;
  float level_up_xp;
  int available_hp;
  int level;
  int gold;
} Player;

typedef struct Enemy {
  Actor actor;
  Weapon weapon;
  int damage;
  int xp_reward;
} Enemy;

typedef enum {
  GAME_PLAYING,
  GAME_PAUSED,
  GAME_LEVEL_UP,
  GAME_OVER,
  GAME_VICTORY,
  GAME_QUIT
} GamePhase;

typedef struct GameState {
  GamePhase phase;

  Player player;

  Enemy enemies[MAX_ENEMIES];
  int enemy_count;
  float enemy_spawn_timer;

  Projectile projectiles[MAX_PROJECTILES];
  int projectile_count;

  Item items[MAX_ITEMS];
  int item_count;

  float elapsed_time;
  int kills;
  float next_level;
} GameState;
