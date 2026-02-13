# CG Engine

This repository contains the source code for the practical assignment of Computer Graphics course at Universidade do Minho.

The assignment had the requirement to implement an engine using **OpenGL 2** capable of loading and rendering arbitrary worlds defined in a custom XML format, ultimately creating a complete solar system with planets, comets and orbit rotations.

## Compiling

Prerequisites:

- [vcpkg](https://vcpkg.io/en/getting-started)
- [CMake](https://cmake.org/download/)
- [MSBuild](https://visualstudio.microsoft.com/downloads/) on Windows or GCC/CLang on Linux and macOS

#### With CLion

1. Open the project in CLion.
2. If prompted to install the toolchain, click `Install`.
3. Navigate to `File` -> `Settings` -> `Build, Execution, Deployment` -> `CMake` and add the following flag to `CMake options`:
   ```bash
   -DCMAKE_TOOLCHAIN_FILE=[path to vcpkg]/scripts/buildsystems/vcpkg.cmake
   ```
   You can find this path by running `vcpkg integrate install` and looking at the output.
4. Reload the CMake project.

#### With no IDE

```bash
$ cd cg-solar-system
$ cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=[path to vcpkg]/scripts/buildsystems/vcpkg.cmake
$ cmake --build build
$ .\build\engine\Debug\cg-solar-system.exe <scene> # For running the engine
$ .\build\generator\Debug\cg-generator.exe <args> # For running the generator
```

You can find the `[path to vcpkg]` by running `vcpkg integrate install` and looking at the output.
