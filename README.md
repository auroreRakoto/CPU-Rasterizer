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
| renders/ | Generated render output (host-shared when using Docker) |

## Build and run

### Docker (recommended)

Docker provides a reproducible Linux build environment with the compiler, CMake, and OpenMP runtime installed. On the host, you need **Git** to clone the repository and **Docker Engine with the Compose plugin** (or Docker Desktop on Windows/macOS). You do not need to install Make, GCC, or CMake on the host.

Clone the repository:

```bash
git clone https://github.com/auroreRakoto/CPU-Rasterizer.git
cd CPU-Rasterizer
```

Build the image and open an interactive shell:

```bash
docker compose run --build --rm cpu-rasterizer
```

The shell starts in `/workspace/projet`. The source code and sample assets are included in the image, so no host source-directory bind mount is required. The `renders/` directory is mounted from the repository and is used to retrieve generated images on the host.

Run the renderer from the interactive container shell:

```bash
../build/pgm
```

The output is written to `renders/mon_image.ppm` in the repository root on the host. Exit the shell with `exit`; the one-off container is automatically removed because of `--rm`.

To rebuild the image after changing source files, run the Compose command again. Source changes on the host are copied into the image at build time.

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

The program loads `data/dino.obj` and `data/dino.ppm`, then writes `../renders/mon_image.ppm`.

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

- The executable currently uses fixed input paths in its entry point; command-line mesh, texture, resolution, and output arguments are not implemented.
- The sample run writes a fixed `renders/mon_image.ppm` output.
- The repository contains example meshes and textures, but no automated test suite or benchmark results are documented here.
- The Docker workflow has not yet been validated on multiple host operating systems.

## Context

This is an educational rendering project focused on understanding the inner workings of a rasterization pipeline: coordinate transformations, triangle coverage, interpolation, depth, lighting, and texturing.

The source tree includes an upstream GPL-3.0 license text file. The repository does not currently expose a root-level LICENSE file, so this README does not claim a repository-wide license.

---

*Developed by Aurore Rakotoarivony as part of the Computer Science engineering curriculum at CPE Lyon.*
