#include "raylib.h"
#include "raymath.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define HP_FONT_SIZE 20
#define HP_FONT_COLOR BLACK
#define HP_FONT_PADDING 5

#define PLAYER_SPEED 180.0f
#define PLAYER_RADIUS 20.0f
#define PLAYER_COLOR BLUE
#define PLAYER_INITIAL_HP 5
#define PLAYER_INVINCIBILITY_TIME 0.75f
#define PLAYER_BLINK_PERIOD 0.1f
#define PLAYER_BLINE_DUTY_CYCLE PLAYER_BLINK_PERIOD / 2.0f

#define ENEMY_SPEED 55.0f
#define ENEMY_RADIUS 20.0f
#define ENEMY_COLOR RED
#define ENEMY_SPAWN_INTERVAL 1.5f
#define MAX_ENEMIES 10
#define ENEMY_INITIAL_HP 5
#define ENEMY_DAMAGE 1

typedef struct Actor {
  Vector2 position;
  Vector2 direction;
  float speed;
  float radius;
  Color color;
  int hp;
  bool was_hit;
  float last_hit_time;
  bool is_invincible;
} Actor;

Actor enemies[MAX_ENEMIES] = {0};

static void update_actor_position(Actor *actor) {
  // keep the actor within the screen bounds
  if (actor->position.x - actor->radius < 0)
    actor->position.x = actor->radius;
  if (actor->position.x + actor->radius > SCREEN_WIDTH)
    actor->position.x = SCREEN_WIDTH - actor->radius;

  if (actor->position.y - actor->radius < 0)
    actor->position.y = actor->radius;
  ;
  if (actor->position.y + actor->radius > SCREEN_HEIGHT)
    actor->position.y = SCREEN_HEIGHT - actor->radius;
}

static Vector2 get_player_movement_vector() {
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

static Vector2 get_enemy_movement_vector(Actor *enemy, Actor *player) {
  Vector2 direction = Vector2Subtract(player->position, enemy->position);
  return Vector2Normalize(direction);
}

static void update_player(Actor *player, float delta_time) {
  player->direction = get_player_movement_vector();
  Vector2 velocity = Vector2Scale(player->direction, player->speed);
  player->position =
      Vector2Add(player->position, Vector2Scale(velocity, delta_time));
  update_actor_position(player);

  if (player->is_invincible) {
    player->last_hit_time += delta_time;
    float blink_phase = fmodf(player->last_hit_time, PLAYER_BLINK_PERIOD);
    player->color = (blink_phase < PLAYER_BLINE_DUTY_CYCLE) ? BLUE : WHITE;

    if (player->last_hit_time >= PLAYER_INVINCIBILITY_TIME) {
      player->is_invincible = false;
      player->last_hit_time = 0;
      player->color = PLAYER_COLOR;
    }
  } else {
    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (CheckCollisionCircles(player->position, player->radius,
                                enemies[i].position, enemies[i].radius)) {
        player->hp -= ENEMY_DAMAGE;
        player->last_hit_time = 0;
        player->is_invincible = true;
        TraceLog(LOG_INFO, "Player hit! HP: %d, %f", player->hp, delta_time);
        break;
      }
    }
  }
}

static int spawn_enemy(Actor *enemies, int enemy_count) {
  if (enemy_count >= MAX_ENEMIES) {
    return enemy_count;
  }

  Actor enemy = {.speed = ENEMY_SPEED,
                 .radius = ENEMY_RADIUS,
                 .color = ENEMY_COLOR,
                 .hp = 2,
                 .position = {0, 0}};

  int wall = GetRandomValue(0, 3);
  switch (wall) {
  case 0: // top wall
    enemy.position.x = GetRandomValue(0, SCREEN_WIDTH);
    enemy.position.y = -enemy.radius;
    break;
  case 1: // right wall
    enemy.position.x = SCREEN_WIDTH + enemy.radius;
    enemy.position.y = GetRandomValue(0, SCREEN_HEIGHT);
    break;
  case 2: // bottom wall
    enemy.position.x = GetRandomValue(0, SCREEN_WIDTH);
    enemy.position.y = SCREEN_HEIGHT + enemy.radius;
    break;
  case 3: // left wall
  default:
    enemy.position.x = -enemy.radius;
    enemy.position.y = GetRandomValue(0, SCREEN_HEIGHT);
    break;
  }

  enemies[enemy_count] = enemy;
  return enemy_count + 1;
}

static void update_enemy(Actor *enemy, Actor *player, float delta_time) {
  enemy->direction = get_enemy_movement_vector(enemy, player);
  Vector2 velocity = Vector2Scale(enemy->direction, enemy->speed);
  enemy->position =
      Vector2Add(enemy->position, Vector2Scale(velocity, delta_time));
  update_actor_position(enemy);
}

static void draw_actor(Actor *actor) {
  DrawCircleV(actor->position, actor->radius, actor->color);
  // add the direction indicttor
  Vector2 end = Vector2Add(actor->position, Vector2Scale(actor->direction, 30));
  DrawLineV(actor->position, end, GREEN);

  // show HP as text above the actor
  const char *hp = TextFormat("%d", actor->hp);
  int width = MeasureText(hp, HP_FONT_SIZE);
  int x =
      actor->position.x - actor->radius + actor->radius - ((float)width / 2);
  int y = actor->position.y - actor->radius - HP_FONT_SIZE - HP_FONT_PADDING;
  DrawText(hp, x, y, HP_FONT_SIZE, BLACK);
}

int main(void) {
  int enemy_count = 0;
  float enemy_spawn_timer = 0;

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2d Survival!");
  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  Actor player = {.position = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f},
                  .speed = PLAYER_SPEED,
                  .radius = PLAYER_RADIUS,
                  .color = BLUE,
                  .hp = PLAYER_INITIAL_HP,
                  .was_hit = false,
                  .is_invincible = false};

  while (!WindowShouldClose()) {
    // Update
    float delta_time = GetFrameTime();

    if (player.hp <= 0) {
      // wait for the player to press R to restart
      if (IsKeyDown(KEY_R)) {
        player.hp = PLAYER_INITIAL_HP;
        player.position = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
        player.last_hit_time = 0;
        player.is_invincible = false;

        for (int i = 0; i < MAX_ENEMIES; i++) {
          enemies[i] = (Actor){0};
        }
        enemy_count = 0;

        continue;
      }
    } else {
      if (enemy_count < MAX_ENEMIES) {
        enemy_spawn_timer += delta_time;
        if (enemy_spawn_timer >= ENEMY_SPAWN_INTERVAL) {
          TraceLog(LOG_INFO, "Spawning enemy %d", enemy_count);
          enemy_count = spawn_enemy(enemies, enemy_count);
          enemy_spawn_timer = 0;
        }
      }

      update_player(&player, delta_time);
      for (int i = 0; i < enemy_count; i++) {
        update_enemy(&enemies[i], &player, delta_time);
      }
    }
    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // draw player
    draw_actor(&player);
    // draw enemy
    for (int i = 0; i < enemy_count; i++) {
      Actor enemy = enemies[i];
      draw_actor(&enemy);
    }

    EndDrawing();
  }

  // clean up and close
  CloseWindow(); // Close window and OpenGL context

  return 0;
}
