# Cyber Defense

Cyber Defense is a console tower-defense game written in C++14. Protect the server from enemies moving along a fixed route by placing towers, starting waves, and managing credits.

## Rules and controls

- `b`: choose a tower type and map coordinate to build.
- `s`: start an enemy wave.
- `n`: advance the simulation by one step.
- `q`: save the current state and quit. A saved state is restored on the next start.
- Enemies reaching the server reduce its health. The game ends when its health reaches zero.
- Defeated enemies award credits. Basic, Fast, and Heavy towers cost 50, 60, and 120 credits; Fast towers shoot twice per step.

## Dependencies

- C++14 compiler: MSVC 2022 or newer, GCC 9 or newer, or Clang 10 or newer.
- CMake 3.16 or newer; a compatible build tool such as Visual Studio/MSBuild, Ninja, or Make.
- Doxygen is optional and required only to generate API documentation.
- Third-party library: `nlohmann/json` 3.11.3, fetched by CMake FetchContent. Initial configuration needs network access.

## Build and run

```sh
cmake -S . -B build
cmake --build build --config Release
```

Run `build/Release/cyber_defense.exe` on Windows multi-configuration generators or `build/cyber_defense` on single-configuration generators.

The Makefile wraps the same CMake workflow:

```sh
make
make run
make test
make clean
```

## Tests

The `tests` directory contains unit tests for `Position`, `Tower`, `Enemy`, and `GameState`, including stream serialization and independent value copying.

```sh
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## API documentation

Public headers contain Doxygen comments with project metadata, type descriptions, and method documentation. If Doxygen is installed, generate the API reference with:

```sh
cmake --build build --target api_docs
```

## Libraries

- `game_data` is a static library containing game data types and their operations.
- `game_persistence` is a static library that stores and restores game state in JSON using `nlohmann/json`.
