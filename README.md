# Voxel Engine

This is a tech demo of an extremely simple voxel-based graphics engine;
built using OpenGL and written in C++.

## Installation

Installation of dependencies can be automatically handled by
devenv.sh using Nix. This can be done on Linux and MacOS systems,
but Windows users will need to download these libraries themselves.

* OpenGL 3.3 [https://www.opengl.org/](https://www.opengl.org/)
* GLFW 3 [https://github.com/glfw/glfw](https://github.com/glfw/glfw)
* glm [https://github.com/g-truc/glm](https://github.com/g-truc/glm)
* stb [https://github.com/nothings/stb](https://github.com/nothings/stb)
  * Note: you must define an environment variable STB_INCLUDE_DIR that points to the location of the stb library's include directory. You can also edit the CMakeLists.txt file to change this.
* libnoise [https://libnoise.sourceforge.net/](https://libnoise.sourceforge.net/)
* GLAD (Included)
* CMake >= 3.20 [https://www.cmake.org/](https://www.cmake.org/)
* Your build system of choice
  * Note: devenv tasks are set up for Ninja usage [https://github.com/ninja-build/ninja](https://github.com/ninja-build/ninja)

## Usage

Create the build directory

```bash
devenv tasks run voxel:setup
```

or

```bash
cmake -B build -G {build system name}
```

Build the executable

```bash
devenv tasks run voxel:build
```

or

```bash
cmake --build build
```

Enter the build directory and run the program

```bash
cd build
./VoxelEngine
```

To setup and build directly using devenv, you can run:

```bash
devenv tasks run voxel
```

## Visuals

![Landscape](./visuals/sshot1.png)

![Top-down](./visuals/sshot2.png)

![Building!](./visuals/sshot3.png)

