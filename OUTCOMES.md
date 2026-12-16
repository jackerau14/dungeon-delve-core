# OUTCOMES — Final Release Evidence Map

This file identifies **ten demonstrable areas of course work** and points to the exact source lines where a reviewer can inspect the implementation. **The exact official wording of the ten course learning outcomes was not supplied with the Final Package instructions.** Accordingly, these headings are descriptive placeholders, not a claim to reproduce the institution's official LO titles. Before submitting, compare them with the course syllabus and rename/reorder them as required. File paths are relative to the repository root; line numbers refer to the final files in this package.

## LO 1 — Diagnose defects and verify behavior through tests
- `tests/regression.cpp` lines 1–52 — legacy regression test setup and assertions.
- `CMakeLists.txt` lines 105–134 — registration and execution of the three original named regressions.
- `TRIAGE.md` — defect causes and repair reasoning (written evidence).

## LO 2 — Manage dynamic ownership and non-owning access
- `include/dungeon_delve.h` lines 107–127 — `unique_ptr` ownership aliases and non-owning `raw()` observations.
- `labs/week01_ownership_audit/ownership_audit.cpp` lines 12–21, 35–40, 43–55, 58–69, 71–91 — allocating, borrowing, and releasing Runes without manual delete.

## LO 3 — Design validated domain-specific value types
- `include/domain_types.h` lines 7–50 — `Coin`, `Damage`, `Dice`, and `Vec2`, including constructor validation and accessors.
- `tests/build02.cpp` lines 8–29 — validation and interaction checks.

## LO 4 — Use operator overloading, references, and class-level behavior
- `include/domain_types.h` lines 14–17, 26–28, 45–49 — overloaded arithmetic/equality operators.
- `include/domain_types.h` lines 52–73 — instance-owned `Purse`, static-only `EncounterMath`, three `resolve()` overloads, `const&` and output reference.
- `src/domain_types.cpp` lines 1–32 — arithmetic and resolution implementations.

## LO 5 — Construct an inheritance hierarchy with virtual bases
- `include/dungeon_delve.h` lines 30–105 — `Entity`, `Combatant`, `Lootable`, and derived Hero/Monster/Merchant classes using virtual inheritance.
- `src/entity_hierarchy.cpp` lines 1–31 — shared polymorphic descriptions and queries.

## LO 6 — Polymorphism within an inheritance structure
- `include/ability.h` lines 24–38 — abstract `Ability` interface and intermediate `AttackAbility` override.
- `src/ability_system.cpp` lines 21–44 — concrete attack overrides; lines 157–175 — dispatch and exception handling.
- `src/abilities/sunder.cpp` lines 7–20 — separately registered ability extension.

## LO 7 — Handle error conditions and exceptions at API boundaries
- `src/ability_system.cpp` lines 124–136, 157–175 — registry validation, factory errors, and exception handling.
- `tests/build04.cpp` lines 54–74 — invalid input and wrapped exception checks.

## LO 8 — Use templates, standard containers and algorithms
- `include/data_layer.h` lines 17–48 — generic `Registry<T>` and `Pool<T>` class templates.
- `include/data_layer.h` lines 50–89 — vector roster, three comparator forms, sorting, and set deduplication.
- `include/data_layer.h` lines 91–116 — legacy C-array adapter in both directions.
- `tests/build05.cpp` lines 17–55 — comparator variants, type instantiation, deduplication, and adapter tests.

## LO 9 — Implement and analyze linked structures and tree algorithms
- `include/structures.h` lines 15–63 — singly linked `InventoryList` operations with iterative cleanup.
- `include/structures.h` lines 65–223 — stack, queue, BST, and traversals.
- `src/structures.cpp` lines 4–44 — BST insertion, lookup, and iterative cleanup.
- `COMPLEXITY.md` — predicted Big-O, measured input-size timings, and explanations.

## LO 10 — Separate an event-driven user interface from domain logic
- `include/front_end_controller.h` lines 9–33 — state snapshot and engine controller interface.
- `src/front_end_controller.cpp` lines 21–70 — state projection and application of engine turns.
- `ui/win32_front_end.cpp` lines 19–48, 50–95 — view refresh, registry-driven button creation, and click/event handlers.
- `CMakeLists.txt` lines 194–199 — independently optional Windows GUI target.
- `UI.md` — written account of the presentation/domain boundary and engine-only tests.

## Reviewer verification

From a fresh clone, run the commands documented in `README.md` and the engine-only configuration with `DD_BUILD_UI=OFF`. The Win32 GUI must additionally be built and exercised on Windows with Visual Studio 2022. This map is based on code evidence, not on unverified claims that the Windows window has been tested in this Linux environment.
