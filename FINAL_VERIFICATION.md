# Final package verification

The following checks were run against the final package on **Linux / GCC 14.2.0 / CMake**. They do **not** establish that the native Win32 window runs on Windows; test that separately in Visual Studio 2022.

| Configuration | Result |
|---|---|
| `course-release` build and `ctest --preset course-release` | 9/9 tests passed |
| `course-debug` with address/undefined-behavior sanitizers and `ctest --preset course-debug` | 9/9 tests passed |
| `DD_BUILD_UI=OFF` Release build and CTest | 9/9 tests passed |

A missing link dependency for `build06_benchmark` was found in the Debug configuration and fixed by linking the target to `dd_engine` in `CMakeLists.txt`. This file documents a **Linux** check. The fresh-directory check should also be repeated on the submitted GitHub tag, because this ZIP does not itself contain Git history.

See `README.md` for exact build and engine-only commands and `OUTCOMES.md` for code evidence. `COMPLEXITY.md` retains the original measured results and test environment rather than passing the numbers off as Windows measurements.
