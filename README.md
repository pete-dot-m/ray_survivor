# Ray Survivor

Ray Survivor is a 2D bullet heaven game built in C23 with [raylib](https://www.raylib.com/).
You steer the blue circle through a swarm of red enemies while your weapon
fires automatically. Stay alive as long as you can and collect the green
XP drops before they disappear.

The current prototype has one arena and no time limit. **Try collecting
5 XP in a single run.** That fills the first XP bar. Level-ups and upgrade
choices are still in development.

## How to play

Download the Windows x64 ZIP or Linux Wayland x64 tarball from
[GitHub Releases](https://github.com/pete-dot-m/ray_survivor/releases).
Extract the archive and open the `ray_survivor` folder. Run
`ray_survivor.exe` on Windows or `./ray_survivor` on Linux.
The run starts as soon as the window opens.

| Key | Action |
| --- | --- |
| WASD or arrow keys | Move, including diagonally |
| R | Start a fresh run after game over |
| Esc | Quit |

On your first run, move in a wide loop to draw enemies away from their
drops, then double back for the XP. Leave yourself a way out of corners.
Your weapon can fire behind you while you move away.

## Combat and pickups

- **Enemies** chase you from the edges of the arena. One starts on screen,
  and another can spawn every 1.5 seconds, up to 10 at once. The number
  above each enemy shows its remaining health.
- **Automatic fire** targets the nearest enemy every 2 seconds. Orange
  shots have a little random spread and travel in a straight line. Each
  shot stops at the first enemy it hits and deals 1 damage. Two hits kill
  an enemy.
- **Health** starts at 5 HP. Touching an enemy costs 1 HP. You flash for
  0.75 seconds afterward and can pass through the swarm without taking
  another hit during that time. The red bar at the top left tracks HP.
  At zero, the run ends.
- **Experience** comes from moving over green pickups. Each defeated
  enemy drops 1 XP, which disappears after 10 seconds. The blue bar at
  the top right tracks XP. Restarting clears your XP and restores full HP.

## Build from source

Use Git, CMake, and a C23 compiler with `nullptr` support. The first
configuration downloads raylib from GitHub. Run the following commands
from the repository root.

### Linux (Wayland)

On Ubuntu 24.04, install the build dependencies and compile with GCC 14.

```sh
sudo apt update
sudo apt install git cmake ninja-build gcc-14 pkg-config \
  libwayland-dev libwayland-bin wayland-protocols libxkbcommon-dev \
  libgl1-mesa-dev libegl1-mesa-dev

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=gcc-14
cmake --build build --target ray_survivor --parallel
./build/ray_survivor
```

The Linux build uses Wayland with X11 disabled. Launch it from a Wayland session.

### Windows (x64)

Open an [MSYS2](https://www.msys2.org/) UCRT64 terminal for these commands.

```sh
pacman -S --needed git mingw-w64-ucrt-x86_64-{gcc,cmake,ninja}
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXE_LINKER_FLAGS=-static
cmake --build build --target ray_survivor --parallel
./build/ray_survivor.exe
```

See the [Release 0 roadmap](SURVIVAL_GAME.md) for planned mechanics and
[src/config.h](src/config.h) for the current gameplay settings.
