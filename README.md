# C++ STL Rasterizer & Renderer

A lightweight, CPU-based 3D mesh viewer written in C++ using the SFML library for rendering. It reads standard ASCII STL files, processes 3D vector transformations on the CPU, and projects the geometry onto a 2D viewport with depth-sorting.

Features:
- ASCII STL Parser: Dynamically reads 3D facets, surface normals, and vertex coordinates directly from an `.stl` file.
- Custom 3D Rotation Pipeline: Implements explicit Euler angle rotations (X, Y, and Z axes) via basic trigonometric matrix operations.
- Painter's Algorithm (Depth Sorting): Utilizes a custom-built pointer-based QuickSort algorithm to sort polygon faces by depth ($Z$-axis average) to handle primitive overlapping and proper occlusion rendering.
- Perspective Projection: Projects 3D space onto a 2D screen coordinate window scaled by dynamic user depth variables.
- Interactive UI: Includes real-time runtime diagnostics showing current rotation angles, loaded filename, and a dynamic FPS meter.

Controls:
- Mouse: Rotate the object freely along the Y and Z axes using your cursor position.
- Mouse Wheel: Zoom in and out (adjusts the 3D scale).
- Arrow Keys: Step-rotate the object manually along the X-axis (Up/Down) and Y-axis (Left/Right).
- A / D Keys: Step-rotate the object manually along the Z-axis.

Prerequisites: 
- You will need to have SFML installed. To install: 
    - Linux (Ubuntu): `sudo apt-get install libsfml-dev`
    - macOS: `brew install sfml`
- You will need a .ttf file named FONT.ttf

Libraries:
- SFML (Simple and Fast Multimedia Library)

Dependencies: 
- iostream
- vector
- cmath
- fstream
- string
- sstream 

Compililation: 
- Makefile route:
    - make
    - ./stl-rasterizer
- g++ command:
    - g++ main.cpp STL_Rasterizer.cpp -o stl-rasterizer -lsfml-graphics -lsfml-window -lsfml-system
    - ./stl-rasterizer

Known limitations:
- ASCII Format Only: The file parser strictly handles ASCII formatted text `.stl` files; binary STL files are not currently supported and will crash/fail to load.
- Asset Dependencies: Requires a valid `FONT.ttf` file present in the execution directory to display the UI text overlays without console errors.
- Accumulative Float Drift: Because rotations are calculated cumulatively over the existing state dataset during mouse movements instead of applying a transformation matrix to static original coordinates, the object model may experience structural deformation/distortion after heavy or prolonged rotation.
- No Backface Culling: The engine sorts all polygons via depth but does not cull triangles facing away from the camera, which can impact performance on high-poly counts.