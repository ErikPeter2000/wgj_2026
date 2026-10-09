# Warwick Game Jam 2026

A custom game and engine developed from scratch for the Warwick Game Jam in January of 2026.
The primary language is C++.
Rendering is done using OpenGL, physics is handled by the Bullet Physics Library, and asset management is done using stb and tinygltf.

## Libraries Used
- [GLAD](https://glad.dav1d.de/): OpenGL Loader Generator.
- [GLM](https://github.com/g-truc/glm): OpenGL Mathematics for linear algebra and transformations.
- [stb](https://github.com/nothings/stb): Single-file public domain libraries for images.
- [tinygltf](https://github.com/syoyo/tinygltf): Header-only C++11 Tiny GLTF 2.0 library, for model management.
- [bullet3](https://github.com/bulletphysics/bullet3): Bullet Physics Library for physics simulation.

## Project Structure
```text
.
├── assets/             # Game assets (models, shaders, textures)
├── blender/            # Source files for 3D models and textures
├── include/            # Header files
│   ├── wgj_2026/       # Core engine and game logic headers
│   └── (libraries)/    # Third-party library headers
├── src/                # Implementation files
│   ├── core/           # Engine core systems (physics, graphics, input)
│   └── main.cpp        # Entry point and demo game setup
├── build.sh            # Quick build script
└── CMakeLists.txt      # CMake configuration
```
Due to the rapid nature of the game jam, the code in `main.cpp` was left rather monolithic.
Decomposing the code would be a priority.

## Screenshot

<p align="center">
  <picture>
    <img src="./.github/media/screenshot.png" width="800" />
  </picture>
</p>

## Game Controls
 - WASD to move.
 - Mouse to look.
 - Shift to sprint.

## Building and Running

### Prerequisites
- C++23 compatible compiler (GCC/Clang)
- CMake 3.10 or higher
- OpenGL development headers
- GLFW for window management and input handling
- Bullet Physics Library

### Using the build script
The simplest way to build the project is using the provided shell script:
```bash
chmod +x build.sh
./build.sh
```

### Using CMake directly
Alternatively, you can use the standard CMake workflow:
```bash
mkdir build && cd build
cmake ..
make
./wgj_2026
```

## Texture and Model Credits
- [Poly Haven](https://polyhaven.com/textures): Textures in this game are sourced from Texture Haven, who provide graphics assets under the CC0 license.

All 3D models were created by the developer using Blender. Any assets may be used without credit.

## Licensing

The project is licensed under the MIT License. See [LICENSE](LICENSE).

This project includes source code from third-party libraries. Their respective
licence texts are provided in the [`LICENSES/`](LICENSES/) directory.

The licences for these libraries apply to their respective source code and do
not alter the licence of the project's own source code.

