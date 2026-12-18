# tic-tac-toe
tic-tac-toe in Qt Widgets

## Build

Build with CMake and Qt 6 Widgets:

```sh
cmake -S . -B build
cmake --build build
```

To cross-compile for 64-bit Windows from Linux, install MinGW and a Windows-target Qt 6 build, then configure with the included toolchain file:

```sh
cmake -S . -B build-windows \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/windows-x86_64.cmake \
  -DBUILD_FOR_WINDOWS=ON \
  -DQt6_ROOT= {path to}/qt/6.x/mingw_64
cmake --build build-windows
```
