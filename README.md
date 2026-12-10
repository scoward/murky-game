# Murky

A small, atmospheric third person town exploration prototype built in C++17 with raylib. The scene uses an original, chunky low-poly fantasy MMO look: richly colored timber-and-plaster houses, peaked roofs, oversized trees, a chapel landmark, warm lanterns, and a dusky sky.

## Requirements

- CMake 3.20 or newer
- A C++17 compiler
- Git and an internet connection for CMake's first configure (CMake fetches raylib 5.5)

## Build and run

### Windows (Visual Studio 2022)

Install Visual Studio 2022 or the Visual Studio 2022 Build Tools with the
**Desktop development with C++** workload, plus CMake 3.20+ and Git. Then run
these commands from PowerShell in the project directory:

```powershell
cmake --preset windows-msvc
cmake --build --preset windows-msvc-release
cmake --build build/windows-msvc --target run --config Release
```

The preset uses the Visual Studio generator, so it finds MSVC even when
`cl.exe` is not on the regular PowerShell `PATH`. The older `build/` directory
may have been configured with a different generator; this preset uses its own
build directory to avoid that cached configuration.

From the project directory, use the Makefile shortcuts:

```sh
make            # configure and build
make run        # build and launch
make clean      # remove generated build files
```

The first configure fetches raylib 5.5, so it needs Git and an internet connection. Later builds reuse that checkout without contacting GitHub. `make clean` removes the `build/` folder, including the fetched dependency. To use CMake directly instead of Make:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

On Windows, the executable is `build/windows-msvc/Release/murky_game.exe` when
using the preset above. With a different multi-configuration build directory,
it is under that directory's `Release/` folder. On macOS or Linux, it is
`build/murky_game`.

## Controls

- **WASD**: walk and strafe
- **Hold left mouse and drag**: orbit the third person camera
- **Hold right mouse and drag**: turn the character and camera together
- **Q / E**: turn left or right
- **V**: toggle first person / third person
- **Mouse wheel**: zoom in or out in third person
- **Left Shift**: move faster
- **Tab**: show or hide the field notes
- **Esc**: quit

The cursor is captured for camera control. In first person, mouse movement looks around and the character follows the view. This is a scene and movement scaffold, with original placeholder geometry and no game assets. It does not include story, dialogue, combat, or investigation systems yet.
