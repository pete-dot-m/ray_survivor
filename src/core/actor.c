#include "actor.h"

void actor_draw(const Actor *actor) {
  DrawCircleV(actor->position, actor->radius, actor->color);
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
