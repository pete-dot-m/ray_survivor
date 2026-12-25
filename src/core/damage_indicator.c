#include "damage_indicator.h"
#include "ui/draw_text.h"

void damage_indicator_init(DamageIndicator *damage_indicator, Vector2 position,
                           int value) {
  damage_indicator->position = position;
  damage_indicator->age = 0.0f;
  damage_indicator->duration = DMG_INDICATOR_DURATION;
  damage_indicator->distance = DMG_INDICATOR_DISTANCE;
  damage_indicator->value = value;
  damage_indicator->rate =
      damage_indicator->distance / damage_indicator->duration;
}

void damage_indicator_update(DamageIndicator *damage_indicator,
                             Vector2 position, float delta_time) {
  if (damage_indicator->duration == 0)
    return;

  damage_indicator->age += delta_time;
  damage_indicator->position.x = position.x;
  damage_indicator->position.y -= damage_indicator->rate * delta_time;

  if (damage_indicator->age >= damage_indicator->duration) {
    damage_indicator->age = 0;
    damage_indicator->duration = 0;
  }
}

void damage_indicator_draw(const DamageIndicator *damage_indicator) {
  if (damage_indicator->duration == 0)
    return;

  if (damage_indicator->age < damage_indicator->duration) {
    const char *dmg = TextFormat("%d", damage_indicator->value);
    draw_text(dmg, damage_indicator->position.x, damage_indicator->position.y,
              HP_FONT_SIZE, RED);
  }
}
