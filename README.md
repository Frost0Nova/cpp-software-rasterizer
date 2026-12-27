# C++ Software Rasterizer

A 3D renderer written from scratch in C++ with no graphics libraries. It draws into a pixel buffer and saves the result as a PPM image.

![triangle](image/triangle.png)
![spinning car](image/multiple-png-to-gif.gif)

## What it does

- class vector 2D and 3D , triangle and mesh using only standard library.
- line drawing using Bresenham's algorithm integer-only.
- triangle filling which is triangle rasterization.
- color interpolation using barycentric weights.
- depth buffer use to determine which triangle is in the front or back.
- perspective projection, project vertex into a srceen.
- a linear transformation, rotation from all axis.
- .obj loading.
- lighting using dot product.

## Build and run

Requires a C++17 compiler (g++ or clang).

for Linux and Mac
```
g++ -std=c++17 -O2 main.cpp -o main 
./main
```

for Windows
```
g++ -std=c++17 -O2 main.cpp -o main 
main.exe
```

The program reads: height, width, mode.

### mode "line"

- The program reads: coordinate of two endpoint (x, y).
- It writes: "drawLine.PPM".
- View the images with a PPM viewer, or convert to PNG.

### mode "triangle"

- The program reads: three corner of triangle and each corner color (x, y, z) , (r, g, b).
- It writes: "triangle.PPM".
- View the images with a PPM viewer, or convert to PNG.

### mode "render"

- The program reads: path of object , coordinate of lightsource and angle.
- It writes: "frame000.ppm", "frame001.ppm", ... in the current folder.
- View the images with a PPM viewer, or convert to PNG.

## How it works (short version)

### mode "line"

The program read input then loop from smaller x to endpoint, use Bresenham's algorithm which accumulate error tell you in this x where should your y is, so then store it into a buffer. See the result in .PPM file

### mode "triangle"

The program read input, projecting each corner, find boundingbox and loop over the box, project every vertices, test each pixel then interpolate them, check depth, store pixel into buffer and depth into depth buffer. See the result in .PPM file

### mode "render"

The program read the path for input, calculate a center and boundingbox, recalculate for every vertices with move, rotation, then do the lighting, project every vertices, test each pixel then interpolate them, check depth, store pixel into buffer and depth into depth buffer. see multiple frame.PPM in folder

[For more details](renderer/README.md)

## Roadmap

- [ ] Back-face culling, near-plane clipping
- [ ] Textures
- [ ] A real-time window
- [ ] A 4x4 matrix pipeline and a movable camera
- [ ] Smooth shading with per-vertex normals


## What I learned

- Since this is my very first personal project so about this project i have to learn about linear algebra and the moment the concept click like how depth buffer store 1 / z, its feel amazing to understanding something so simple yet so cleaver.

- With first time doing project its differ from solving LeetCode problem since doing LeetCode you solve one problem and that one problem but this, you build tools for problem but the goal is not the solving the problem, is about building what you want to see

- There was one time i had a problem with cube rendering while i was implementing top-left rule, there was some pixel that were overwritten by the back face of the cube 

- So i try too run a few testcase apparently there was some problem with depth buffer so i look further in value and printed it out, its looked like "0.754999936 0.754999995" which differ by about 6e-8. That's one gap between neighboring floats. 

- In conclusion, it was a float rounding error so i put tolerance value to decide if two value is equal

- Maybe is not as complate right now but i'm planning to build it continually

(I used an AI tool for the document template and some feedback. The explanations and code are written by me.)