# CPU Rasterizer

> A custom C++ software rasterizer that recreates key stages of a 3D rendering pipeline on the CPU.

This project was developed as part of my Computer Science engineering studies at **CPE Lyon**. It explores the mathematics and algorithms behind 3D graphics by implementing rendering operations directly in C++, rather than relying on a GPU graphics API for the rendering pipeline.

The program loads a textured 3D mesh, transforms its geometry, rasterizes its triangles, performs depth testing, applies lighting, and writes the resulting image to a PPM file.

## Render examples

<table>
  <tr>
    <td align="center">
      <img width="400" alt="Textured plane rendered by the CPU rasterizer" src="https://github.com/user-attachments/assets/03bb12ad-0d09-4ba4-881d-6f54959833eb" />
      <br />
      <em>Plane rendering</em>
    </td>
    <td align="center">
      <img width="400" alt="Textured dinosaur mesh rendered by the CPU rasterizer" src="https://github.com/user-attachments/assets/a731cf7a-6a70-40aa-99c6-7f4743661417" />
      <br />
      <em>Dinosaur rendering</em>
    </td>
  </tr>
</table>

## Rendering pipeline

The project implements several stages commonly found in a traditional rasterization pipeline:

1. **Geometry transformation** — model, view, and perspective projection matrices transform mesh vertices.
2. **Vertex processing** — projected positions, normals, and lighting attributes are prepared for rasterization.
3. **Triangle rasterization** — triangles are converted into pixel fragments using scanline-based filling.
4. **Attribute interpolation** — vertex attributes, including colors and texture coordinates, are interpolated across triangles.
5. **Visibility** — a Z-buffer performs per-pixel depth testing.
6. **Shading and texturing** — Phong illumination and texture sampling contribute to the final pixel colors.
7. **Image output** — the rendered image is written in PPM format.

### Implemented techniques

- Bresenham line drawing across all octants.
- Triangle scanline filling.
- Color and fragment-attribute interpolation.
- Z-buffer depth testing.
- Model, view, and perspective projection matrices.
- Phong illumination (ambient, diffuse, and specular components).
- Per-vertex and per-fragment shading paths.
- UV texture-coordinate interpolation and texture sampling.
- Projective-space correction for texture mapping.
- Mesh loading from OBJ files.

## Technology

- **Language:** C++
- **Standard:** C++11
- **Build systems:** CMake and Make
- **Parallel support:** OpenMP flags are configured in the build files.
- **Output format:** PPM

## Project structure

| Path | Description |
| --- | --- |
| CMakeLists.txt | Root CMake build configuration |
| projet/Makefile | Alternative Make-based build |
| projet/data/ | Example OBJ meshes and PPM textures |
| projet/src/discrete/ | Discrete drawing and rasterization algorithms |
| projet/src/image/ | Image, color, texture, and Z-buffer handling |
| projet/src/lib/ | Supporting math and mesh utilities |
| projet/src/render_engine/ | Rendering pipeline and shading implementation |
| projet/src/local/ | Local executable entry point |

## Build and run

### Run with Docker (recommended)

Docker provides a reproducible Linux build environment with the compiler, CMake, and OpenMP runtime installed. You only need Docker Engine and the Compose plugin on the host.

From the repository root:

```bash
docker compose up --build
```

The container builds the renderer and runs it from `projet/`, where the bundled mesh and texture paths are resolved. The `projet/` directory is mounted into the container, so the generated `projet/mon_image.ppm` remains available on the host.

To run it again without rebuilding:

```bash
docker compose up
```

To remove the container:

```bash
docker compose down
```

The current renderer uses fixed input paths (`data/dino.obj` and `data/dino.ppm`) and writes `mon_image.ppm` in its working directory.

### Build natively

The project was developed for Linux. On Windows, use **WSL with Ubuntu**.

### Requirements

On Ubuntu or WSL:

```bash
sudo apt update
sudo apt install build-essential cmake git
```

The build configuration also enables OpenMP on Unix-like systems. Make sure your compiler supports it.

### 1. Clone the repository

```bash
git clone https://github.com/auroreRakoto/CPU-Rasterizer.git
cd CPU-Rasterizer
```

### 2. Build with CMake

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

### 3. Run the renderer

The current entry point uses fixed example paths relative to the **working directory**. Run it from the `projet/` directory so it can find the bundled mesh and texture:

```bash
cd projet
../build/pgm
```

The program currently loads `data/dino.obj` and `data/dino.ppm`, then writes the rendered image to `mon_image.ppm` in the current directory.

### Alternative: Makefile

From the repository root:

```bash
cd projet
make
./pgm
```

To remove the Makefile build output:

```bash
make clean
```

## Current limitations

- The executable currently uses fixed input paths in its entry point; command-line mesh, texture, and output arguments are not implemented.
- The sample run writes `mon_image.ppm` rather than selecting an output path from command-line arguments.
- The repository contains example meshes and textures, but no automated test suite or benchmark results are documented here.
- The build instructions have been checked against the repository's build files and entry point, but have not been executed as part of this documentation update.

## Context

This is an educational rendering project focused on understanding the inner workings of a rasterization pipeline: coordinate transformations, triangle coverage, interpolation, depth, lighting, and texturing.

The source tree includes an upstream GPL-3.0 license text file. The repository does not currently expose a root-level LICENSE file, so this README does not claim a repository-wide license.

---

*Developed by Aurore Rakotoarivony as part of the Computer Science engineering curriculum at CPE Lyon.*
