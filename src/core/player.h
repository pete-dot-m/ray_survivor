#pragma once
#include "../types.h"

void player_init(Player *player);
void player_update(GameState *game, float delta_time);
void player_draw(const Player *player);
