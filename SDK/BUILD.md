# Custom ReXGlue for Raskulls PC v0.1.5

The D3D12 renderer comes from https://github.com/rexglue/rexglue-sdk at tag v0.15.0 with the adjacent rexglue-color.patch applied. This patch includes both newly added shader build files. The game source at v0.1.5 should include the corresponding F4 menu in src/raskulls_overlays.h.

In an x64 Developer CMD with Python 3.10+, CMake, Clang, Ninja and the Windows SDK installed, start beside this file.

```cmd
set "PATCH=%CD%\rexglue-color.patch"
git clone --branch v0.15.0 --recursive https://github.com/rexglue/rexglue-sdk.git ReXGlue-015-Color
cd ReXGlue-015-Color
git apply --check "%PATCH%"
git apply "%PATCH%"
cmake --preset win-amd64 -B out/color-build -DCMAKE_BUILD_TYPE=Release -DREXGLUE_BUILD_TESTS=OFF -DCMAKE_INSTALL_PREFIX="%CD%\out\color-install"
cmake --build out/color-build --config Release --parallel 6
cmake --install out/color-build --config Release --prefix "%CD%\out\color-install"
dir /s /b out\color-install\rexglue.exe
```

FXC runs at configure time. If necessary, set FXC_EXE to the Windows SDK x64 fxc.exe path. Use the directory above bin containing the installed tool as REX_SDK. Configure the game with the win-amd64-release preset and -DCMAKE_PREFIX_PATH="%REX_SDK%" in a fresh build directory. Follow the game project's TU2 code generation instructions. Check the deployed rexgpu-xenos-d3d12.dll matches the patched install.
