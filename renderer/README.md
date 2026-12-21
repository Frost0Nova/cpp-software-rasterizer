# C++ Software Rasterizer

A 3D renderer written from scratch in C++ with no graphics libraries.
It draws into a pixel buffer and saves the result as a PPM image.

## Features
- Custom vec3 vec2 math class and vertex triangle mesh geometry class
- PPM image output
- Bresenham line drawing (integer-only), all directions, clipped at the edges
- Fills triangles using edge functions with bounding-box clipping
- Interpolate colors across triangle
- Depth buffer works on real coordinate
- Rotation

## Roadmap
- [x] Triangle filling
- [x] Depth buffer
- [ ] 3D transforms and .obj loading

## Build and run
g++ -O2 main.cpp -o main
./main