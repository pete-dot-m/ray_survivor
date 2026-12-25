#pragma once

#include "../types.h"

void damage_indicator_init(DamageIndicator *damage_indicator, Vector2 position,
                           int value);
void damage_indicator_update(DamageIndicator *damage_indicator,
                             Vector2 position, float delta_time);
void damage_indicator_draw(const DamageIndicator *damage_indicator);
