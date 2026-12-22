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
| projet/data/ | Example OBJ meshes and PPM textures bundled into the Docker image |
| projet/src/discrete/ | Discrete drawing and rasterization algorithms |
| projet/src/image/ | Image, color, texture, and Z-buffer handling |
| projet/src/lib/ | Supporting math and mesh utilities |
| projet/src/render_engine/ | Rendering pipeline and shading implementation |
| projet/src/local/ | Local executable entry point |
| renders/ | Runtime render output inside the Docker container |

## Build and run

### Docker (recommended for a reproducible interactive environment)

Docker provides the compiler, CMake, OpenMP runtime, and terminal image viewer inside the container. No C++ toolchain is required on the host.

#### Requirements

- **Windows and macOS:** Docker Desktop and Git.
- **Linux:** Docker Engine, the Docker Compose plugin, and Git.

Make sure Docker Desktop (or the Docker service on Linux) is running before using Compose.

#### 1. Clone the repository

```bash
git clone https://github.com/auroreRakoto/CPU-Rasterizer.git
cd CPU-Rasterizer
```

#### 2. Build and start the interactive environment

From the repository root:

```bash
docker compose up -d --build
```

This builds the image and starts a persistent container. Source code and generated render files stay inside the container; no host directory is mounted.

#### 3. Enter the container

```bash
docker compose exec cpu-rasterizer bash
```

The shell starts in `/workspace/projet`.

#### 4. Run the rasterizer and view the result

Inside the container:

```bash
../build/pgm
chafa ../renders/mon_image.ppm
```

The first command renders the sample dinosaur mesh and writes `/workspace/renders/mon_image.ppm`. The second displays the image directly in the terminal using Chafa.

The executable also accepts optional paths for the mesh and texture. The arguments are positional: first the OBJ mesh, then the PPM texture.

Use the bundled defaults:
```bash
../build/pgm
chafa ../renders/mon_image.ppm
```

Choose another mesh and texture:
```bash
../build/pgm data/plane.obj data/plane.ppm
chafa ../renders/mon_image.ppm
```

You can also mix and match them:
```bash
../build/pgm data/dino.obj data/plane.ppm
```

If omitted, the paths default to `data/dino.obj` and `data/dino.ppm`. The output path remains fixed at `../renders/mon_image.ppm`.

You can run the executable again or use other commands in the same container. To leave the shell, use `exit`; the container remains running.

To stop the environment:

```bash
docker compose down
```

If you change C++ source files, rebuild the image and recreate the container:

```bash
docker compose up -d --build --force-recreate
```

### Build natively

The project was developed for Linux. On Windows, use **WSL with Ubuntu**.

#### Requirements

On Ubuntu or WSL:

```bash
sudo apt update
sudo apt install build-essential cmake git
```

The build configuration also enables OpenMP on Unix-like systems. Make sure your compiler supports it.

#### 1. Clone the repository

```bash
git clone https://github.com/auroreRakoto/CPU-Rasterizer.git
cd CPU-Rasterizer
```

#### 2. Build with CMake

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

#### 3. Run the renderer

Run from the `projet/` directory so the relative mesh and texture paths resolve:

```bash
cd projet
../build/pgm
```

The program accepts an optional OBJ mesh path followed by an optional PPM texture path. If omitted, it loads `data/dino.obj` and `data/dino.ppm`. The rendered image is written to `../renders/mon_image.ppm`.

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

- Mesh and texture paths can be supplied as positional command-line arguments; the output path is currently fixed to `renders/mon_image.ppm`.
- Resolution and output-path command-line arguments are not implemented.
- The repository contains example meshes and textures, but no automated test suite or benchmark results are documented here.
- Chafa displays a terminal approximation of the rendered image; it is not a full-resolution graphical image viewer.

## Context

This is an educational rendering project focused on understanding the inner workings of a rasterization pipeline: coordinate transformations, triangle coverage, interpolation, depth, lighting, and texturing.

The source tree includes an upstream GPL-3.0 license text file. The repository does not currently expose a root-level LICENSE file, so this README does not claim a repository-wide license.

---

*Developed by Aurore Rakotoarivony as part of the Computer Science engineering curriculum at CPE Lyon.*
