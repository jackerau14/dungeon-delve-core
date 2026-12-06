# Build 06 — Visual Studio 2022 setup and GitHub files

This package builds on the supplied Build 05 repository. It adds **Build 06** without removing the earlier content.

## Files to upload/change in your existing GitHub repository

| Path | Action |
|---|---|
| `include/structures.h` | NEW |
| `src/structures.cpp` | NEW |
| `src/build06_demo.cpp` | NEW |
| `tests/build06.cpp` | NEW |
| `tests/build06_benchmark.cpp` | NEW |
| `COMPLEXITY.md` | NEW (measured GCC Release data; replace with your MSVC timings if required) |
| `CMakeLists.txt` | REPLACE (appends Build 06 targets to original) |
| `BUILD06_VISUAL_STUDIO.md` | NEW, optional guidance |

Do not overwrite other files. **Do not upload the ZIP as a replacement for your Git repository.** GitHub ZIP archives have no `.git` history.

## Build in Visual Studio 2022

1. Use **File > Open > Folder** and choose the repository folder containing `CMakeLists.txt`.
2. Open **View > Terminal**, navigate to the repository root if necessary.
3. Build using the Debug preset for correctness:

```powershell
cmake --preset course-debug-msvc
cmake --build --preset course-debug-msvc --config Debug
ctest --test-dir build/course-debug-msvc -C Debug --output-on-failure
```

4. Build and run the Release benchmark to collect measurements on **your own** Windows computer:

```powershell
cmake --preset course-release
cmake --build --preset course-release --config Release --target build06_benchmark
.\build\course-release\Release\build06_benchmark.exe
```

5. Compare the Windows results with the recorded GCC/Linux measurements in `COMPLEXITY.md`. If your instructor requires your machine's numbers, replace the table with the MSVC results, noting CPU, compiler, optimization, and that sorted BST input uses 1k/3k/6k sizes.

6. Run `build06_demo.exe` in Debug if desired. It demonstrates inventory, undo, turn order, and both traversals.

## GitHub tag — only after confirming tests pass and latest changes are committed

If files were uploaded through the GitHub website, pull into your local repository first (`git status` then `git pull origin main` when clean). Then run:

```powershell
git status
git tag build-06
git push origin build-06
```

If edits are made locally instead of uploaded via the website, commit them before tagging:

```powershell
git add -A
git commit -m "Build 6: structures by hand"
git push origin main
git tag build-06
git push origin build-06
```

Submit **`build-06`** in Canvas, not the ZIP. Never create the tag on an older commit.

## Implementation choices

- `InventoryList` is truly singly-linked, using a `unique_ptr` next link only.
- `ActionStack` stores snapshots of hero HP/gold for undo. Its `Hero*` is **borrowed**, so the hero must outlive the undo records.
- `TurnQueue` is FIFO with an owning front pointer and a borrowed tail pointer. Queue turns in their chosen initiative order.
- `SkillTree` is an **unbalanced BST**. Both recursive and iterative in-order traversals are available. The iterative traversal uses a custom pointer-linked frame stack, not `std::stack`.
- The list, stack and queue use iterative clear/destruction to avoid recursively freeing 100,000 nodes. The tree also clears iteratively.
- No standard-library container is used **inside** these four structures; `<vector>` is used only in the separate benchmark for reproducible shuffled keys.

