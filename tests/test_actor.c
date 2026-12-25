#include "config.h"
#include "core/actor.h"
#include "test.h"

#include <stdlib.h>

static int test_left_boundary(void) {
  Actor actor = {
      .position = {-10.0f, 100.0f},
      .radius = 20.0f,
  };

  actor_constrain_position(&actor);

  CHECK_FLOAT(actor.position.x, 20.0f);
  CHECK_FLOAT(actor.position.y, 100.0f);

  return EXIT_SUCCESS;
}

static int test_bottom_right_corner(void) {
  Actor actor = {.position = {SCREEN_WIDTH + 100, SCREEN_HEIGHT + 100},
                 .radius = 20.0f};

  actor_constrain_position(&actor);

  CHECK_FLOAT(actor.position.x, SCREEN_WIDTH - actor.radius);
  CHECK_FLOAT(actor.position.y, SCREEN_HEIGHT - actor.radius);

  return EXIT_SUCCESS;
}

int main(void) {
  int failures = 0;

  failures += test_left_boundary() != EXIT_SUCCESS;
  failures += test_bottom_right_corner() != EXIT_SUCCESS;

  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
