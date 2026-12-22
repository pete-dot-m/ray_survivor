#pragma once

#include "types.h"

void game_reset(GameState *game);
void game_update(GameState *game, float delta_time);
void game_draw(const GameState *game);
