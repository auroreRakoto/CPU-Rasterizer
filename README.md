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

### Docker (recommended for a simpler build)

The original native build instructions are kept below. As an additional improvement, the project now provides a Docker environment to make building and running the rasterizer easier and more reproducible across Windows, Linux, and macOS.

Docker includes the compiler, CMake, and OpenMP runtime inside the container. You do not need to install GCC, CMake, Make, or OpenMP on your host.

#### Requirements

- **Windows and macOS:** Docker Desktop and Git.
- **Linux:** Docker Engine, the Docker Compose plugin, and Git.

Make sure Docker Desktop (or the Docker service on Linux) is running before using Compose.

#### 1. Clone the repository

```bash
git clone https://github.com/auroreRakoto/CPU-Rasterizer.git
cd CPU-Rasterizer
```

#### 2. Build the image and open the interactive environment

From the repository root, run this command in PowerShell, Command Prompt, Windows Terminal, macOS Terminal, or a Linux terminal:

```bash
docker compose run --build --rm cpu-rasterizer
```

This builds the Docker image and opens an interactive Bash shell inside the container. The shell starts in `/workspace/projet`.

#### 3. Run the rasterizer

Inside the container:

```bash
../build/pgm
```

The program loads the sample mesh and texture, renders the image, and writes the result to:

```text
renders/mon_image.ppm
```

The `renders/` directory is reserved for generated output. Rendered images are local build artifacts and should not be committed to Git.

Leave the container with:

```bash
exit
```

The one-off container is automatically removed when it exits because the command uses `--rm`.

If you change C++ source files, rebuild the image with `docker compose run --build --rm cpu-rasterizer` before running the program again.

#### 4. View the rendered image

The renderer produces a PPM image. Open `renders/mon_image.ppm` with an image viewer that supports PPM, such as GIMP.

You can also open it with the default application associated with PPM files:

- **Windows (PowerShell):** `Start-Process .\renders\mon_image.ppm`
- **macOS:** `open renders/mon_image.ppm`
- **Linux:** `xdg-open renders/mon_image.ppm`

If your default image viewer does not support PPM, use GIMP or convert the file to PNG with ImageMagick:

```bash
magick renders/mon_image.ppm renders/mon_image.png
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
- Docker provides a convenient build environment, but bind-mount behavior for generated files should still be checked on each host platform.

## Context

This is an educational rendering project focused on understanding the inner workings of a rasterization pipeline: coordinate transformations, triangle coverage, interpolation, depth, lighting, and texturing.

The source tree includes an upstream GPL-3.0 license text file. The repository does not currently expose a root-level LICENSE file, so this README does not claim a repository-wide license.

---

*Developed by Aurore Rakotoarivony as part of the Computer Science engineering curriculum at CPE Lyon.*
