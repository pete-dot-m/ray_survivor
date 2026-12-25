#pragma once

#include "../types.h"

void actor_update(Actor *actor, float delta_time);
void actor_draw(const Actor *actor);
void actor_constrain_position(Actor *actor);
