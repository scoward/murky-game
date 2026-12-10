# Murky

A small, atmospheric third person town exploration prototype built in C++17 with raylib. The scene is assembled from simple 3D shapes so the project stays easy to understand and extend: a dim main street, branching lanes, warm street lamps, dark timbered buildings, and a ring of trees around town.

## Requirements

- CMake 3.20 or newer
- A C++17 compiler
- Git and an internet connection for CMake's first configure (CMake fetches raylib 5.5)

## Build and run

From the project directory:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/murky_game
```

On Windows, run `build\Release\murky_game.exe` after building with a multi-configuration generator. On macOS or Linux, the executable is `build/murky_game`.

## Controls

- **WASD**: walk
- **Mouse**: orbit the third person camera
- **Mouse wheel**: zoom
- **Left Shift**: move faster
- **Tab**: show or hide the field notes
- **Esc**: quit

The cursor is captured for camera control. This is a scene and movement scaffold, with original placeholder geometry and no game assets. It does not include story, dialogue, combat, or investigation systems yet.
