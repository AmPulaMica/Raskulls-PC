# Building Raskulls PC v0.1.2

## Prerequisites

- Windows x64 and Visual Studio 2022 Build Tools with C++ tools and Windows SDK.
- CMake, Ninja, and an LLVM/Clang toolchain compatible with **ReXGlue SDK 0.15.0**.
- Build the patched ReXGlue 0.15.0 Windows AMD64 SDK using [SDK/BUILD.md](SDK/BUILD.md). The custom D3D12 DLL provides the F4 color controls. Set `REX_SDK` to the directory containing `bin/rexglue.exe` in your patched install. Adjust the example path below.
- Your own compatible **extracted Raskulls base-game files** and **extracted Title Update 2** files. Proprietary game files are not included in this repository.

## Prepare local game/update files

1. Put the compatible extracted base game in `assets/`, including `assets/default.xex`. It must match `expected_xex.sha256`.
2. From your extracted Title Update 2 files, place `default.xexp` **next to** `assets/default.xex` for patched code generation and runtime loading.
3. Keep the rest of the extracted Title Update 2 resource folders available locally; these are provided at launch via `--title.update_root` or RecompLauncher Easy Setup.
4. Optionally retain your original **Reinforcements 1** and **Reinforcements 2** DLC package files for setup. Do not commit any of these packages.

ReXGlue's `vfs dump` command can extract compatible packages. Check `rexglue vfs dump --help` for the installed SDK's syntax. Do not commit extracted executable, title-update or DLC content.

## Generate and compile

In an x64 Native Tools Command Prompt, at the repository root:

```cmd
set "REX_SDK=C:\SDKs\ReXGlue-0.15.0-color\win-amd64"
"%REX_SDK%\bin\rexglue.exe" codegen skull_manifest.toml
cmake --preset win-amd64-release --fresh -DCMAKE_PREFIX_PATH="%REX_SDK%"
cmake --build out/build/win-amd64-release --parallel 10
```

The TU2-specific `skull_manifest.toml` includes the function-table layout and switch-table configuration used by this build. **Do not substitute the older base-game manifest** when building the TU2 version.

The v0.1.2 source includes `src/raskulls_achievement_hook.cpp`, registered through `CMakeLists.txt`. It bypasses a problematic achievement-enumeration operation without requiring a manual edit to generated C++. The hook was tested in the development build, but a completely fresh source rebuild should still be verified before publishing a binary.

## Run the development build

Prepare the output directory using your existing local project setup, including the original compatible game files and expected hash. For example:

```cmd
copy /Y expected_xex.sha256 out\build\win-amd64-release\
cd out\build\win-amd64-release
skull.exe --title.update_root="C:\path\to\extracted\TU2" --app.user_root="C:\path\to\test-user"
```

Make sure the executable can find the prepared base-game assets, `default.xexp`, and required runtime DLLs. RecompLauncher handles its own setup and installation paths. If testing from a clean output directory, copy the necessary **user-supplied** game files and configured runtime support files into their expected locations first.

For debugging, use the separate `win-amd64-relwithdebinfo` preset if available. The resulting `skull.pdb` can be used to map crash offsets to generated C++ source; do not assume offsets are identical across build configurations.

## Verification checklist

- Base game launches with Title Update 2 applied (`0.0.3.3` in the logs).
- RecompLauncher Easy Setup accepts **two extracted folders** (base game and TU2) and **two optional original DLC packages** (Reinforcements 1 and 2).
- Story Mode and Multiplayer launch with both DLCs; restart and retest to check persistence.
- Achievement unlocks still function and the enumeration-related crash does not recur in the tested scenarios.
- Build the code after regenerating it to confirm the source-level workaround remains active.

## Attribution and distribution

See `CREDITS.md`, `rexglue-COPYING.txt`, and `rexglue-NOTICE.txt`. Review the original project and SDK licenses before distributing. Make corresponding source available where required. No original copyrighted Xbox game assets, update resources, executable patches or DLCs should be bundled in the public source repository or release ZIP.
