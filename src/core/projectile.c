#include "projectile.h"
#include "core/enemy.h"
#include "raymath.h"

static void _remove_projectile(GameState *game, int index) {
  game->projectiles[index] = game->projectiles[game->projectile_count - 1];
  game->projectile_count--;
}

void projectiles_update(GameState *game, float delta_time) {
  for (int i = 0; i < game->projectile_count; i++) {
    Projectile *projectile = &game->projectiles[i];
    Vector2 velocity = Vector2Scale(projectile->direction, projectile->speed);
    projectile->position =
        Vector2Add(projectile->position, Vector2Scale(velocity, delta_time));

    // remove projectiles that are out of bounds
    if (projectile->position.x < 0 || projectile->position.x > SCREEN_WIDTH ||
        projectile->position.y < 0 || projectile->position.y > SCREEN_HEIGHT) {
      _remove_projectile(game, i);
      i--; // stay on the same index to check the swapped projectile
      continue;
    }

    // check for collisions with enemies
    for (int j = 0; j < game->enemy_count; j++) {
      Enemy *enemy = &game->enemies[j];
      if (CheckCollisionCircles(projectile->position, projectile->radius,
                                enemy->actor.position, enemy->actor.radius)) {
        enemy_damage(enemy, projectile->base_damage);
        _remove_projectile(game, i);
        i--; // stay on the same index to check the swapped projectile
        break;
      }
    }
  }
}

void projectiles_draw(const GameState *game) {
  for (int i = 0; i < game->projectile_count; i++) {
    const Projectile *projectile = &game->projectiles[i];
    DrawCircleV(projectile->position, projectile->radius, projectile->color);
  }
}
