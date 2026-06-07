*This project has been created as part of my engineer in computer science degree at CPE Lyon by Aurore Rakotoarivony.*

# Projective Rendering -- Custom CPU Rasterization Pipeline

## Overview

This project implements a custom CPU-based rasterization pipeline in
C++.\
Its goal is to reproduce the fundamental stages of the traditional
OpenGL rendering pipeline entirely on the CPU.

The renderer processes 3D meshes and generates a final 2D image (.ppm) containing the shaded and textured result.

The project simulates:

-   Geometry transformations
-   Perspective projection
-   Triangle rasterization
-   Depth buffering (Z-buffer)
-   Phong lighting (per-vertex and per-fragment)
-   Texture mapping

By rebuilding these mechanisms manually, the project provides a deeper
understanding of how modern GPU pipelines transform and render 3D
geometry into 2D images.

------------------------------------------------------------------------

## Features

### Rasterization

-   Bresenham line drawing (all octants)
-   Color interpolation between vertices
-   Triangle scanline filling
-   Attribute interpolation across fragments

### Visibility

-   Z-buffer implementation
-   Per-pixel depth testing

### Lighting

-   Phong illumination model:
    -   Ambient
    -   Diffuse
    -   Specular
-   Per-vertex shading
-   Optional per-fragment shading

### Transformations

-   Model / View / Projection matrices
-   Custom perspective projection
-   Camera system

### Texturing

-   UV interpolation
-   Texture sampling
-   Projective space correction

### Mesh Support

Includes example meshes demonstrating: - Lighting - Texturing - Depth
testing

------------------------------------------------------------------------

# How to use

The exact commands for building and running the executable are detailed below.

## Inputs:

- the path of a 3D mesh file (.obj)
- the path of a texture image (.ppm)
- the path of the output image to generate

## Output:

- a rendered image in .ppm format

Example Output:

The point of view depends on the initial orientation and position of the `.obj` file. By modifying or rotating the mesh before rendering, different views of the same object can be generated.

<table>
  <tr>
    <td align="center">
      <img width="400" height="250" alt="plane_render" src="https://github.com/user-attachments/assets/03bb12ad-0d09-4ba4-881d-6f54959833eb" />
      <br />
      <em>Plane rendering</em>
    </td>
    <td width="30"></td>
    <td align="center">
      <img width="400" height="250" alt="dino_renderer" src="https://github.com/user-attachments/assets/a731cf7a-6a70-40aa-99c6-7f4743661417" />
      <br />
      <em>Dino rendering</em>
    </td>
  </tr>
</table>

------------------------------------------------------------------------

# Installation Guide (Windows + WSL Recommended)

This project was designed for Linux environments.

On Windows, the recommended approach is to use WSL (Windows Subsystem
for Linux).

------------------------------------------------------------------------

## Summary

1.  Install WSL\
2.  Install dependencies\
3.  Clone repository\
4.  Build with CMake\
5.  Run executable

------------------------------------------------------------------------

## 1️⃣ Install WSL

Open PowerShell as Administrator:

    wsl --install

Restart your computer.

After reboot: - Ubuntu installs automatically - Create your Linux
username and password

------------------------------------------------------------------------

## 2️⃣ Install Required Packages

Open Ubuntu terminal and run:

    sudo apt update
    sudo apt upgrade -y
    sudo apt install build-essential cmake git

------------------------------------------------------------------------

## 3️⃣ Clone the Repository

Inside your Linux home directory:

    git clone https://github.com/auroreRakoto/Rasterisation.git
    cd Rasterisation

------------------------------------------------------------------------

## 4️⃣ Build

### Recommended: CMake

    mkdir build
    cd build
    cmake ..
    make


### Alternative: Using the Makefile

    cd projet
    make
------------------------------------------------------------------------

## 5️⃣ Run

### CMake:

    ./pgm "../projet/data/plane.obj"　 "../projet/data/plane.ppm"  "plane_render.ppm"
    ./pgm "../projet/data/dino.obj"<img width="400" height="250" alt="plane_render" src="https://github.com/user-attachments/assets/02d3f22a-4bd1-4e92-8972-e2a2a79648ec" />
　"../projet/data/dino.ppm"  "dino_render.ppm"

### Makefile:

    ./pgm "data/plane.obj"　"data/plane.ppm" "plane_render.ppm"
    ./pgm "data/dino.obj"　"data/dino.ppm" "dino_render.ppm"

------------------------------------------------------------------------

# Clean Build

If something breaks:

    rm -rf build
    mkdir build
    cd build
    cmake ..
    make

------------------------------------------------------------------------

# Platform Notes

This project uses Linux-specific libraries:

-   execinfo
-   dlfcn

Native Windows compilation is not recommended. WSL provides a fully
compatible environment.

------------------------------------------------------------------------

# Educational Purpose

This project demonstrates:

-   Manual rendering pipeline reconstruction
-   CPU-based fragment processing
-   Mathematical foundations of 3D rendering
