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
$ cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=[path to vcpkg]/scripts/buildsystems/vcpkg.cmake
$ cmake --build build
```

You can find the `[path to vcpkg]` by running `vcpkg integrate install` and looking at the output.

#### Running

- **Engine**:
  ```bash
  ./build/engine/cg-engine assets/scenes/<scene.xml>
  ```
- **Generator**:
  ```bash
  ./build/generator/cg-generator <shape> <parameters> <output_file>
  ```

## Generator

The generator is used to create 3D models of basic shapes. The output files are saved in `assets/models/`.

### Usage

```bash
./build/generator/cg-generator <shape> <parameters> <output_file>
```

The last parameter is always the name of the output file.

### Examples

- **Plane**: Create a plane with side 1 and 2 divisions.
  ```bash
  ./build/generator/cg-generator plane 1 2 plane.obj
  ```

- **Box**: Create a box with side 2 and 3 divisions.
  ```bash
  ./build/generator/cg-generator box 2 3 box.obj
  ```

- **Sphere**: Create a sphere with radius 1, 10 slices and 10 stacks.
  ```bash
  ./build/generator/cg-generator sphere 1 10 10 sphere.obj
  ```

- **Cone**: Create a cone with radius 1, height 2, 10 slices and 5 stacks.
  ```bash
  ./build/generator/cg-generator cone 1 2 10 5 cone.obj
  ```

- **Cylinder**: Create a cylinder with radius 1, height 2, 10 slices and 5 stacks.
  ```bash
  ./build/generator/cg-generator cylinder 1 2 10 5 cylinder.obj
  ```

- **Torus**: Create a torus with inner radius 2, outer radius 3, 20 slices and 20 stacks.
  ```bash
  ./build/generator/cg-generator torus 2 3 20 20 torus.obj
  ```

- **Patch**: Create a Bezier surface from a patch file (e.g., the teapot).
  ```bash
  ./build/generator/cg-generator patch assets/patch/teapot.patch 10 bezier_10.3d
  ```
