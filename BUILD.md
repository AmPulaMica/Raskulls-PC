# Building Raskulls PC v0.1.0

## Prerequisites

- Windows x64, Visual Studio 2022 Build Tools with Desktop development with C++ and Windows SDK.
- CMake 3.25 or newer, Ninja, and LLVM/Clang compatible with ReXGlue 0.13.1.
- ReXGlue SDK **0.13.1**, available from https://github.com/rexglue/rexglue-sdk (documentation: https://docs.rexglue.com/).
- Your own compatible Raskulls game package or extracted game files. Original game data is not provided.

## Prepare the game files

Extract the original game package using the matching SDK's `rexglue vfs dump` command (see `rexglue vfs dump --help` for syntax), or copy your already extracted game files into the repository's local `assets/` directory. `assets/default.xex` and the accompanying game data must be present. The SHA-256 hash of `default.xex` must match `expected_xex.sha256`.

## Generate and compile

Open an x64 Native Tools Command Prompt for VS 2022 in the repository root. Set `REX_SDK` to your own SDK installation; the following uses an example location:

```cmd
set "REX_SDK=C:\SDKs\ReXGlue-0.13.1\win-amd64"
"%REX_SDK%\bin\rexglue.exe" codegen skull_manifest.toml
cmake --preset win-amd64-release --fresh -DCMAKE_PREFIX_PATH="%REX_SDK%"
cmake --build out/build/win-amd64-release --parallel 10
```

The manifest and `skull_config.toml` define the version-specific recompilation settings. Generated code is intentionally not included in this source export. The commands above follow the tested project's build layout; a clean build from this exported source has not yet been independently verified. If your SDK is elsewhere, adjust `REX_SDK`. If needed, review the exported `CMakePresets.json` for machine-specific paths before configuring.

## Run the development build

```cmd
copy expected_xex.sha256 out\build\win-amd64-release\
robocopy "%REX_SDK%\bin" "out\build\win-amd64-release\tools" /E /R:1 /W:1
cd out\build\win-amd64-release
skull.exe
```

The development executable can discover the repository's extracted assets. A portable build uses an `assets/` directory beside the executable and the matching extractor in `tools/`. The large SDK copy above is for development only; the distributed runtime uses a trimmed set of dependencies. Preserve existing `skull.toml` and `user/` when updating a local installation.

## Attribution and distribution

See `CREDITS.md`, `rexglue-COPYING.txt`, `rexglue-NOTICE.txt`, and any original project license or permission terms. SDK source is upstream, not included in this export. Make the exact corresponding SDK source available as required by its applicable license when distributing binaries. Review the project source and permissions separately from the game files. The compatibility hash does not establish purchase ownership.
