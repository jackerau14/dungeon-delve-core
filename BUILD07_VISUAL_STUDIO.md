# Week 07 — Visual Studio 2022

The uploaded repository did not contain a GUI scaffold. This update supplies a native Win32 desktop UI available on Windows only.

1. Open the repository folder (the one containing `CMakeLists.txt`) in **Visual Studio 2022**.
2. Use the `course-debug-msvc` preset. Allow CMake to configure; in the CMake cache, `DD_BUILD_UI` defaults to `ON` on Windows.
3. Choose **Build > Build All**. Fix any Windows-specific build errors before tagging.
4. Choose `dungeon_delve_gui.exe` in the startup item menu; press **Ctrl+F5**. Check roster, Kobold encounter, ability buttons, live event log, and New Encounter.
5. The buttons are generated from the registered ability list; adding an ability to the registry changes the buttons without UI edits. The button triggers the Kobold's ability and Ash counterattacks using existing engine combat logic.
6. To test without the UI, set `DD_BUILD_UI=OFF` in the CMake cache, reconfigure, build, then run **Test > Run All Tests** or use the terminal commands below.

From a **Developer PowerShell** terminal in the repository root:

```powershell
cmake --preset course-debug-msvc -DDD_BUILD_UI=OFF
cmake --build --preset course-debug-msvc
ctest --preset course-debug-msvc --output-on-failure
```

To re-enable the GUI:

```powershell
cmake --preset course-debug-msvc -DDD_BUILD_UI=ON
cmake --build --preset course-debug-msvc
```

The Windows `.exe` normally lives under `build/course-debug-msvc/Debug/`, though Visual Studio may present it directly as a startup target.

Once the UI runs and tests pass, commit/push all updated files to `main`, then use `git tag build-07` and `git push origin build-07`. Submit only `build-07` in Canvas unless instructed otherwise.
