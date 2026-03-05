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

# Installation Guide (Windows + WSL Recommended)

This project was designed for Linux environments.

On Windows, the recommended approach is to use WSL (Windows Subsystem
for Linux).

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

    cd ~
    git clone https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git
    cd YOUR_REPOSITORY

If the source files are inside a `projet/` directory:

    cd projet

------------------------------------------------------------------------

# Compilation

## Recommended: CMake

    mkdir build
    cd build
    cmake ..
    make

Run:

    ./pgm "../projet/data/plane.obj"　"../projet/data/plane.ppm"  "image_name.ppm"
    ./pgm "../projet/data/dino.obj"　"../projet/data/dino.ppm"  "image_name.ppm"


------------------------------------------------------------------------

## Alternative: Using the Makefile

    cd projet
    make
    ./pgm "data/plane.obj"　"data/plane.ppm" "image_name.ppm"
    ./pgm "data/dino.obj"　"data/dino.ppm" "image_name.ppm"

------------------------------------------------------------------------

# Windows File Access (WSL)

Windows files are accessible under:

    /mnt/c/

Example:

    C:\Users\YourName\Documents

becomes:

    /mnt/c/Users/YourName/Documents

Compiling inside `/mnt/c` is slower.

For better performance:

    cp -r /mnt/c/Users/YourName/Documents/Rasterisation ~/
    cd ~/Rasterisation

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

# Execution Directory

The executable must be run from inside the `projet/` directory\
so that the `data/` folder is accessible.

------------------------------------------------------------------------

# Educational Purpose

This project demonstrates:

-   Manual rendering pipeline reconstruction
-   CPU-based fragment processing
-   Mathematical foundations of 3D rendering

------------------------------------------------------------------------

# Summary

1.  Install WSL\
2.  Install dependencies\
3.  Clone repository\
4.  Build with CMake\
5.  Run executable
