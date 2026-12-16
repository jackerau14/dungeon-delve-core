# Dungeon Delve — Final Package

**IS 267 · C++ Programming II**  
**Final release tag:** `final`  
**Language:** C++20 · **Build system:** CMake 3.21+ · **Supported toolchains:** Visual Studio 2022 (MSVC), GCC, or Clang.

This repository contains the completed Dungeon Delve engine, Builds 1–7, their tests, the Week 1 and Week 3 concept labs, and the optional native-Windows graphical front end. The game includes typed values, entity and ability hierarchies, a keyed bestiary and roster, linked structures, and an event-driven UI controller.

## Build from a fresh clone

Use a terminal with Git and CMake installed. On Linux, macOS, or a GCC/Clang environment:

```bash
git clone https://github.com/jackerau14/dungeon-delve-core.git
cd dungeon-delve-core
cmake --preset course-release
cmake --build --preset course-release
ctest --preset course-release --output-on-failure
```

The console game can be run from `./build/course-release/dungeon_delve` on Linux/macOS. The debug preset enables address/undefined-behavior sanitizers for GCC/Clang:

```bash
cmake --preset course-debug
cmake --build --preset course-debug
ctest --preset course-debug --output-on-failure
```

On Windows with **Visual Studio 2022** and the Desktop development with C++ workload installed, open the repository folder in Visual Studio or use **Developer PowerShell**:

```powershell
cmake --preset course-debug-msvc
cmake --build --preset course-debug-msvc --config Debug
ctest --preset course-debug-msvc --output-on-failure
```

The GUI target is Windows-only. After the MSVC build, choose `dungeon_delve_gui.exe` from Visual Studio's startup target dropdown, or find it in `build/course-debug-msvc/Debug/`. The window shows the roster, current encounter, event log, and ability buttons generated from the runtime registry. Select an ability to advance a turn, or choose **New Encounter** to reset. The GUI source is `ui/win32_front_end.cpp`.

## Verify the engine without any UI

The `DD_BUILD_UI` CMake option controls whether the Windows GUI executable is created. The engine, controller, and all test targets do not depend on the window code. Verify an engine-only build in a separate build directory:

```bash
cmake -S . -B build/engine-only -DCMAKE_BUILD_TYPE=Release -DDD_BUILD_UI=OFF
cmake --build build/engine-only
ctest --test-dir build/engine-only --output-on-failure
```

On Windows, the equivalent MSVC commands are:

```powershell
cmake -S . -B build/engine-only-msvc -G "Visual Studio 17 2022" -DDD_BUILD_UI=OFF
cmake --build build/engine-only-msvc --config Debug
ctest --test-dir build/engine-only-msvc -C Debug --output-on-failure
```

**Note:** Windows GUI compilation and the interactive window need to be checked on a Windows machine; the Linux verification covers the engine/controller, not the Win32 window.

## Architecture overview

| Area | Files | Responsibility |
|---|---|---|
| Core combat and entities | `include/dungeon_delve.h`, `src/dungeon_delve.cpp`, `src/entity_hierarchy.cpp` | Game state, legacy compatibility, encounters and polymorphic entity capabilities. |
| Value types | `include/domain_types.h`, `src/domain_types.cpp` | `Coin`, `Damage`, `Dice`, `Vec2`, and typed encounter helpers. |
| Abilities | `include/ability.h`, `src/ability_system.cpp`, `src/abilities/` | Abstract ability API, registry, virtual dispatch and extensions. |
| Data layer | `include/data_layer.h` | Party roster, indexed bestiary integration, encountered species, templates and legacy loot bridge. |
| Hand-built structures | `include/structures.h`, `src/structures.cpp` | Linked inventory, action stack, turn queue, and binary search tree. |
| UI controller | `include/front_end_controller.h`, `src/front_end_controller.cpp` | Copies domain state for display and accepts turn requests; no Win32 dependencies. |
| Window | `ui/win32_front_end.cpp` | Win32 controls, event handling, and screen refresh only. |
| Tests | `tests/` | Original regression tests plus Build 2–7 tests and benchmark programs. |

The runtime ability list comes from `available_abilities()`. The GUI does not hardcode ability names or calculate damage. `FrontEndController::take_turn()` handles the engine action, then the UI calls `snapshot()` to refresh the view. The optional GUI is kept separate by `DD_BUILD_UI`.

## Documentation and evidence

- `TRIAGE.md` — original defects and ownership decisions.
- `BUILD02_NOTES.md` — typed value decisions and parameter passing.
- `HIERARCHY.md` — entity hierarchy design.
- `POLYMORPHISM.md` — virtual ability dispatch and extension cost.
- `CONTAINERS.md` — container choices and benchmark measurements.
- `COMPLEXITY.md` — hand-built structures, predicted Big-O, and measured timings.
- `UI.md` — presentation/domain separation and engine-only results.
- `OUTCOMES.md` — source-file line references for ten learning-outcome areas.

**Measurement qualification:** `COMPLEXITY.md` describes measurements from a Linux GCC Release build, rather than claiming the results were measured using the student's Windows computer. Rerun `build06_benchmark` in Release to obtain machine-specific results.

## With two more weeks

I would first run the GUI and full suite on a clean Windows machine, automate both the Windows GUI build and the Linux engine-only tests in continuous integration, and add a repeatable GUI interaction test. I would also reduce the remaining legacy integer ability tags and public combat fields, migrating the old engine behind cleaner interfaces without breaking the existing regression tests. Those changes would make future abilities easier to add and the releases easier for someone else to verify.

## Release checklist

1. Confirm the GUI starts and ability buttons work in Visual Studio 2022.
2. Confirm a fresh clone builds and tests using the documented presets.
3. Review `OUTCOMES.md` against the instructor's **official wording** for all ten course outcomes (the exact course-outcome list was not included with the supplied final-package instructions).
4. Commit the final docs and changes, tag `final`, push the `main` branch and tags, then submit `final` in Canvas.
