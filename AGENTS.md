# Repository guide

ray_survivor is a C23 game built with raylib. The current entry point in
`src/main.c` opens an 800 × 450 example window at 60 FPS.

## Build and verify

Run from the repository root.

```sh
cmake -S . -B build
cmake --build build --target ray_survivor --parallel
./build/ray_survivor
```

- CMake fetches raylib from its master branch. Initial configuration needs
  Git and network access. Linux builds enable Wayland and disable X11.
- Build after edits and check compiler warnings. No CTest tests are registered.
  For visual or input changes, run in a graphical session, exercise the changed
  behavior, and confirm the window closes cleanly.
- Keep generated files and fetched dependencies in `build/` out of commits.
  Some build outputs appear in `git status`, so stage files explicitly.

## Source conventions

- CMake recursively discovers `src/*.c` and adds `src/` to the include path.
- Follow the two-space indentation, same-line braces, and camelCase locals
  in `src/main.c`.
- Update game state before drawing. Keep rendering between `BeginDrawing()`
  and `EndDrawing()`. Unload GPU resources before `CloseWindow()`.
- Use `ASSETS_PATH` for files under the repository's `assets/` directory.
  The macro includes a trailing slash, as in `ASSETS_PATH "tilemap/tilemap.png"`.
