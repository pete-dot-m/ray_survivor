#pragma once

#include "../types.h"

void enemies_update(GameState *game, float delta_time);
bool enemy_spawn(GameState *game);
void enemies_draw(const GameState *game);
void enemy_damage(Enemy *enemy, int damage);
