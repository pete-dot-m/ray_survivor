# Unit testing Ray Survivor with CTest

Ray Survivor already uses CMake, and the GitHub Actions workflow invokes
CTest. This guide shows how to add tests in plain C, starting with a single
headless test executable. The examples are proposed changes.

Each test executable has its own `main()`. CTest runs it and uses its exit
status to determine whether the test passed. Zero means success and any
nonzero value means failure.

## 1. Project structure

Add a `tests/` directory alongside `src/`, mirroring the gameplay modules
where appropriate. Start with the actor suite and add the others as needed.

```text
ray_survivor/
├── CMakeLists.txt
├── assets/
├── src/
│   ├── config.h
│   ├── types.h
│   ├── game.c
│   ├── main.c
│   └── core/
│       ├── actor.c
│       ├── enemy.c
│       ├── player.c
│       └── projectile.c
└── tests/
    ├── CMakeLists.txt
    ├── test.h
    ├── test_actor.c
    ├── test_enemy.c
    ├── test_player.c
    └── test_projectile.c
```

## 2. Enable testing in CMake

Add this block at the bottom of the root `CMakeLists.txt`.

```cmake
include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
```

`include(CTest)` provides the `BUILD_TESTING` option, which defaults to
enabled. To disable testing for a particular build directory, run:

```sh
cmake -S . -B build -DBUILD_TESTING=OFF
```

CMake caches this option. Pass `-DBUILD_TESTING=ON` to enable it again.

## 3. Create the first test

The existing `actor_constrain_position()` function is a good starting point.
It modifies a supplied structure deterministically and requires no window.

### tests/test_actor.c

```c
#include "core/actor.h"
#include "config.h"

#include <stdio.h>
#include <stdlib.h>

static int test_left_boundary(void) {
  Actor actor = {
      .position = {-10.0f, 100.0f},
      .radius = 20.0f,
  };

  actor_constrain_position(&actor);

  if (actor.position.x != 20.0f) {
    fprintf(stderr, "Expected x=20, got %f\n", actor.position.x);
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

static int test_bottom_right_corner(void) {
  Actor actor = {
      .position = {SCREEN_WIDTH + 100, SCREEN_HEIGHT + 100},
      .radius = 20.0f,
  };

  actor_constrain_position(&actor);

  if (actor.position.x != SCREEN_WIDTH - actor.radius ||
      actor.position.y != SCREEN_HEIGHT - actor.radius) {
    fprintf(stderr, "Actor escaped bottom-right boundary\n");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

int main(void) {
  int failures = 0;

  failures += test_left_boundary() != EXIT_SUCCESS;
  failures += test_bottom_right_corner() != EXIT_SUCCESS;

  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
```

### tests/CMakeLists.txt

```cmake
add_executable(test_actor
    test_actor.c
    ${PROJECT_SOURCE_DIR}/src/core/actor.c
)

target_include_directories(test_actor PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(test_actor PRIVATE raylib)

add_test(NAME actor COMMAND test_actor)
```

Linking raylib resolves the drawing functions in `actor.c`. The test never
calls `InitWindow()`, so it can run headlessly on GitHub Actions. CTest
reports one suite named `actor` containing both checks.

## 4. Build and run

Run these commands from the repository root.

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Example output:

```text
Test project /home/pete/src/ray_survivor/build
    Start 1: actor
1/1 Test #1: actor ............... Passed    0.01 sec

100% tests passed, 0 tests failed out of 1
```

| Command                                      | Purpose                             |
| -------------------------------------------- | ----------------------------------- |
| `ctest --test-dir build`                     | Run all tests                       |
| `ctest --test-dir build -N`                  | List registered tests               |
| `ctest --test-dir build -V`                  | Show verbose output                 |
| `ctest --test-dir build -R actor`            | Run tests whose names match `actor` |
| `ctest --test-dir build --rerun-failed`      | Rerun failed tests                  |
| `ctest --test-dir build -j 4`                | Run up to four tests concurrently   |
| `ctest --test-dir build --output-on-failure` | Show output from failed tests       |

## 5. Create a small testing helper

A shared header can report the file, line number, and failed expression
without repeating the same error handling in every test.

### tests/test.h

```c
#pragma once

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition)                                      \
  do {                                                        \
    if (!(condition)) {                                       \
      fprintf(stderr, "%s:%d: FAILED: %s\n",                  \
              __FILE__, __LINE__, #condition);                \
      return EXIT_FAILURE;                                    \
    }                                                         \
  } while (0)

#define CHECK_FLOAT(actual, expected)                         \
  CHECK(fabsf((actual) - (expected)) < 0.0001f)
```

Include `"test.h"` in `test_actor.c` and replace the first test with this
version. It also checks that clamping the X coordinate leaves Y unchanged.

```c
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
```

**Keep checks active in Release builds.** The GitHub workflow uses Release
builds, which typically define `NDEBUG` and disable standard `assert()`.
The helpers above remain active and return a failure status to the caller.

## 6. Share gameplay code through a static library

As the number of suites grows, put the gameplay code in a static library
that the game and test executables can all link against.

```text
                ray_survivor_core
                   (library)
                       │
           ┌───────────┼─────────────┐
           ▼           ▼             ▼
     ray_survivor   test_actor    test_enemy
       (main.c)
```

In the root `CMakeLists.txt`, replace the existing game source collection
and executable declaration with the following target structure. Keep the
raylib setup and Git version detection.

```cmake
file(GLOB CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ui/*.c"
)

add_library(ray_survivor_core STATIC
    src/game.c
    ${CORE_SOURCES}
)

target_include_directories(ray_survivor_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(ray_survivor_core PUBLIC raylib)

add_executable(ray_survivor src/main.c)
target_link_libraries(ray_survivor PRIVATE ray_survivor_core)
```

Move the existing `GAME_VERSION` and `ASSETS_PATH` compile definitions to
`ray_survivor_core` with `PUBLIC` visibility. This makes them available to
the HUD and executable. Apply the project's warning flags to the library
as well. Keep `src/main.c` out of the library so each test can supply its
own entry point.

Replace the single-suite `tests/CMakeLists.txt` from section 3 with a helper
that registers each suite. Enable each call once its source file exists.

```cmake
function(add_game_test name)
    add_executable(test_${name} test_${name}.c)
    target_link_libraries(test_${name} PRIVATE ray_survivor_core)
    add_test(NAME ${name} COMMAND test_${name})
endfunction()

add_game_test(actor)
# add_game_test(player)
# add_game_test(enemy)
# add_game_test(projectile)
```

Once `tests/test_upgrades.c` exists, one line registers the new suite.

```cmake
add_game_test(upgrades)
```

## 7. What to test

| Module     | Suggested checks                                        |
| ---------- | ------------------------------------------------------- |
| Actor      | All four boundaries, corners, unchanged valid positions |
| Player     | Initial HP, movement speed, damage, invincibility       |
| Enemy      | Spawn distance, population limit, pursuit, separation   |
| Projectile | Damage, collision removal, out-of-bounds removal        |
| Items      | Expiration, pickup, XP reward                           |
| Game       | Reset state, game over, pause behavior                  |
| Leveling   | XP thresholds, overflow, multiple level-ups             |
| Upgrades   | Stat increases, maximum values, stacking                |

Start with conditions that should always hold after a gameplay update.
For example, in a test with a populated `GameState game`:

```c
CHECK(game.enemy_count <= MAX_ENEMIES);
CHECK(game.projectile_count <= MAX_PROJECTILES);
CHECK(game.player.actor.hp >= 0);
CHECK(game.player.fire_interval > 0.0f);
```

Add tests for planned mechanics as those features become playable.

## 8. Make gameplay logic easier to test

Separate input handling from movement so tests can supply a direction
without a keyboard. A possible interface for `core/player.h` is:

```c
Vector2 player_read_input(void);

void player_move(Player *player,
                 Vector2 direction,
                 float delta_time);
```

After implementing these functions, the game can pass live input to the
movement function.

```c
Vector2 direction = player_read_input();
player_move(player, direction, delta_time);
```

A test can supply a fixed direction and simulate half a second instantly.

```c
static int test_player_movement(void) {
  Player player = {0};

  player.actor.position = (Vector2){100, 100};
  player.actor.speed = 180.0f;
  player.actor.radius = 20.0f;

  player_move(&player, (Vector2){1, 0}, 0.5f);

  CHECK_FLOAT(player.actor.position.x, 190.0f);
  CHECK_FLOAT(player.actor.position.y, 100.0f);

  return EXIT_SUCCESS;
}
```

Use the same pattern for spawn positions, upgrade selection, and collision
detection. Supplying fixed inputs makes a failure easy to reproduce.

## 9. Run tests in GitHub Actions

The current workflow builds only the game executable.

```yaml
- name: Build
  run: cmake --build build --target ray_survivor --parallel 2
```

Once the first suite is registered, replace the build and test steps in
`.github/workflows/build.yml` with:

```yaml
- name: Build
  run: cmake --build build --parallel 2

- name: Test
  run: ctest --test-dir build --output-on-failure --no-tests=error
```

Building the default target includes the test executables.
`--no-tests=error` makes CI fail if test discovery breaks. The release
workflow will then require the Windows and Linux test runs to pass before
uploading archives.

## Suggested rollout

1. Extract the core static library and verify that the game still builds
   and runs. Alternatively, try the standalone actor suite in section 3
   first and switch to the library when you add more suites.
2. Add the actor boundary tests and shared test helpers. Enable the CI
   checks once CTest discovers the suite.
3. Add regression tests alongside bug fixes and new mechanics. Projectile
   removal, enemy separation, and XP progression are good next candidates.
