#include "actor.h"
#include "core/damage_indicator.h"

void actor_update(Actor *actor, float delta_time) {
  damage_indicator_update(&actor->damage_indicator, actor->position,
                          delta_time);
}

void actor_draw(const Actor *actor) {
  DrawCircleV(actor->position, actor->radius, actor->color);
  if (actor->damage_indicator.duration > 0) {
    damage_indicator_draw(&actor->damage_indicator);
  }
}

void actor_constrain_position(Actor *actor) {
  // keep the actor within the screen bounds
  if (actor->position.x - actor->radius < 0)
    actor->position.x = actor->radius;
  if (actor->position.x + actor->radius > SCREEN_WIDTH)
    actor->position.x = SCREEN_WIDTH - actor->radius;

  if (actor->position.y - actor->radius < 0)
    actor->position.y = actor->radius;
  if (actor->position.y + actor->radius > SCREEN_HEIGHT)
    actor->position.y = SCREEN_HEIGHT - actor->radius;
}
