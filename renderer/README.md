# Renderer internals

[Back to the project overview](README.md)

<!-- This file is for someone who wants to understand how the renderer works.
     Keep explanations here, and link to them from the main README instead of copying them. -->

This file is for me someone who wants to understand how this project works.
This contain all the concept behind all the function and math in this project, some of my understanding maybe wrong so i'm open for any correction to make it better understanding and sorry for trouble in advace, my english is not that good, i write from what i think is right.

## Pipeline

<!-- List the stages in order, one line each, from reading a model to writing an image.
     For each stage, say which file or function does it. -->

1. Read the input.
2. Load the model using. (igonring vertex normal and texture coordinate)
3. Culculate for model center and size use for normalize using function boundingBox in class mesh.
4. Setting buffer and depth buffer each frame using function fillBlack blacked the buffer and setting depth buffer to 1.
5. Normalize every vertices and rotate it all togather.
6. Calculate lighting for every triangle in model.
7. Projecting every vertices.
8. Render all triangle.
9. Save a buffer into .PPM.

## Conventions

<!-- The facts a reader could easily get wrong. Fill in the real answer for each: -->

- Color range: 0 to 1
- Depth: 0
- Screen origin and which way y points: At (0 , 0) and y is growing downward
- Pixel center position used for the inside test: (width / 2 , height / 2)
- Index base: .obj files vs. the mesh in memory: In .obj is 1 to n, for class is 0 to n - 1
- What space (model, camera, screen) each class's positions are in: Model is in 3D so the camera but the screen is 2D
- What measurement do angle use: In degree

## Files

<!-- One line per file: what it is for. -->

| File | Purpose |
|------|---------|
|main.cpp  |Using for runing the program|
|raster.h  |Using for storing most of a function to run program|
|vec2.h    |Using for making most work with 2D vector easier|
|vec3.h    |Using for making most work with 3D vector easier|
|vertex.h  |Using for making a base class triangle|
|triangle.h|Using for storing a triangle and do the calculating related to triangle|
|mash.h    |Using for storing a model vertices and faces|

## Concepts

### Bresenham's algorithm

To draw a line on the screen we need a whole number but in a line equation it can not be always true since a line passes between pixels, so at each x you have to pick y. rounding each y would work, but it needs floating-point math at every step. So instead we track an error and use it to decide when to step because we just need a way to tell us that in is x should y step up 1 or not.

That why error comes to a play, and what i mean by error is the real y minus y we actually drew, thats the way to tell if y that should draw be step up or not. 

lets say what a line from (0, 0) to (10, 3) and m is equal to dy / dx (dy = the difference between the two y values , dx = the difference between the two x values) once you get m you can solve for c later which in this case m = 0.3 and c = 0

```
y = mx + c
y = 0.3·x
```

| x  | real y | screen row | float error | integer error |
|----|--------|------------|-------------|---------------|
| 0  | 0.0    | 0          | 0           | 0             |
| 1  | 0.3    | 0          | 0.3         | 6             |
| 2  | 0.6    | 1          | -0.4        | -8            |
| 3  | 0.9    | 1          | -0.1        | -2            |
| 4  | 1.2    | 1          | 0.2         | 4             |
| 5  | 1.5    | 2          | -0.5        | -10           |
| 6  | 1.8    | 2          | -0.2        | -4            |
| 7  | 2.1    | 2          | 0.1         | 2             |
| 8  | 2.4    | 2          | 0.4         | 8             |
| 9  | 2.7    | 3          | -0.3        | -6            |
| 10 | 3.0    | 3          | 0           | 0             |

As you can see in the table when the error reaches 0.5, the row steps up by 1, and the error goes down by 1 because the pixel we drew moved up which is whats rounding is about 0 or plus 1, error itself tell us when to step up when reach threshold of 0.5.

And integer version its just a scale up version the float version by 2·dx (dx = the difference between the two x values), why 2·dx, first we need to cancel out the term that make float which is m thats why we multiply dx and why multiply 2 too, to make a threshold of 0.5 a integer.

Now we have a integer version which error each will adding by 2·dy, a threshold of dx and whats you subtract instead of 1 now will be 2·dx.

### Triangle rasterization

To make one triangle you need to know which pixel inside or outside, if Each edge extends into an infinite line, and the line splits the plane into two sides. A pixel is inside the triangle if, for every edge, it's on the same side as the corner that isn't on that edge. For edge A→B, that corner is C, so p must be on the same side of that line as C. 

```
(b.x − a.x) · (p.y − a.y) − (b.y − a.y) · (p.x − a.x)
```

The formula measures how far the pixel p is from the edge's line, multiplied by the edge's length, and the sign tells you which side p is on. (come from how you turn an edge 90 degree to a left and then take a dot of a vertor p which can tell you how it angle)

Do this all three cornor if all signed agree thats mean p is inside a triangle if not then is outside but except 0 which mean that p is exactly on the line.

(in my code use 2D cross which can be calculate an area of parallelogram which is spanned by the two edges, twice the triangle which can tell left, right by how vector place)

### Barycentric weight

Using for blending vertex colors in triangle which this is fomula, for a triangle ABC, any point P can be written as a weighted combination. ABC and P can be use for interpolate color for point P or depth for point P and u, v and w is weight of each corner ABC.

```
P = u·A + v·B + w·C with u + v + w = 1
```

For how to find eight of each corner, using area of the triangle formed by the pixel and the opposite edge and triangle itself, from now on i will called an area of ABC a base and triangle P a tp.

```
tp / base = weight
```

A way to explain this is we have an area of two triangle divide it would give us a ratio, but why point p and opposite edge of each corner. It will you the fomula that cancel out until you have a height of that corner and P from base opposite edge of each corner which tell you how much of that cornor have in P.

(in my code use 2D cross which can be calculate an area of parallelogram which is spanned by the two edges, twice the triangle but the idea is the same)

### Projecting

When we calculate, we usually work with real 3D coordinate but in screen we have only 2D so we have somehow make it fit in xy plain thats called projection

So in setup we have cemera at (0, 0, 0) and screen at plain (width, height, 1), so we want to know if this coordinate p would end up in where is screen in order to do that we use an idea of similar triangle.

If a camera is just a ray that cast to p, we will see a ray that cut a screen and p would make a triangle and its a similar triangle so we can apply a fomula to each axis xy to know where it would end up

```
x' / d = x / z      so      x' = d · x / z
y' / d = y / z      so      y' = d · y / z
```

x' is a projected x and y' is a projected y on a screen

### Depth buffer

The problem about depth is you cannot simply store z to use on depth buffer because it have to work with weighting either, thats why we need a ratio that tell you how far your point from camera which need an endpoint in this case an inf so everything go down to 0 with inf. With that being said we need a function that squeeze range into 0 to 1 to work with weight and 1 / x works just fine and also 1 / x tells you how much that point will scale down which can be a way to tell how deep this point is. (further the z is, the scale down it will be)

and for it to work with interpolation (barycentric weighting) it have to be linear function but 1 / x itself is not linear.

```
a·x + b·y + c·z = d
```

Any flat surface in 3D, including your triangle's plane, satisfies an equation of the form, Divide the whole plane equation by z gives you.

```
a·(x / z) + b·(y / z) + c = d·(1 / z)

1 / z = (a·x' + b·y' + c) / d
```

x' and y' are seceen position by divide z from similar triangle, since the right-hard side is a constant times x' , constant times y' and plus constant which is linear thats mean 1 / z is linear in x', y' plain.

### Normalize, Rotate and Lighting

#### Normalize

when loading an object, the model could not in range of -1 to 1 to deal with this is to find the longgest length of each axis and then divide it by 2. 

Why? The longgest of each axis at the origin would sit between range -size / 2 to size / 2 so by divide every vertices by that value size / 2 would set back every vertices into a range of -1 to 1

#### Rotate

to rotate a vertices it can be done by matrix multiplication, as fomula below

rotate around z axis
```
x' = x·cos θ − y·sin θ
y' = x·sin θ + y·cos θ
z' = z
```

rotate around x axis
```
x' = x
y' = y·cos θ − z·sin θ
z' = y·sin θ + z·cos θ
```

rotate around y axis
```
x' =  x·cos θ + z·sin θ
y' =  y
z' = −x·sin θ + z·cos θ
```

(come from how i hat, j hat and k hat change when apply rotate)

but apply this rotate these rotation around origin if we want a model to rotate on its own we have to make move it back to the origin, apply rotation then move back which can done by find model center, subtract a center to a vertices, rotate then move back by adding center back

A way to find a center we need a MIN and MAX of all axis to calculate (bounding box), then find a median of all axis and thats the center

#### lighting

To do the lighting you need to know how much a face of a triangle face a lightsource, this can be done by using a dot product of a normal vector (a vector that is perpendicular to a face of a triangle) and a vertor go from origin to lightsource.

But those vector have to normalize (a normalize vector means a vector that have size of 1) first so that we measure only an angle as fomula.

```
a·b = |a|·|b|·cos θ
```

With both size 1 meaning a dot b is cos θ and that also tell you how much weight that is to depth.

### Float rounding

basiclly when float go though multiple calculation a float cannot keep precise that much so in have rounding nearest neighbors, example like 0.754999936 0.754999995 every number that fall into 0.5 - 1.0 range will get rounding around 6e-8 gap between neighbors float. 

When working with depth is normal to have same depth on pixel with same edge different triangle but with rounding the number may get rounding up so thats why we have a tolerance to decide that if different of two number this small it should be consider equal.


## Design decisions

<!-- For each decision: what you chose, and WHY. Write it as if explaining to someone who wasn't there. -->

### Depth stored as 1 - 1/z

you can use either 1 / z or 1 - 1 / z, it works just fine but different meaning for 1 / z, 0 means far and 1 means near opposite in 1 - 1 / z.

### Depth tolerance

Since float keep 7 significant digits meaning first 7 digit is raliable. weight value is between 0 and 1 so most a digit i care would 7 then 1e-7 works but it would be too tight with this it would cover around 1 gap so 1e-6 is perfect for this covering around 16 gaps

### Fill rule for shared edges

For triangle rendering you have should whather when rendering you want an edge of triangle or not, if yes then it might be scenario where you overwrite an shared edges which give wrong result, if not then between an shared edges would leave a gap.
For this problem solve with "top-left rule" meaning when a pixel is on an edge of triangle should be consider inside when an edge is top or left edge

### Vertex for a triangle

Originally triangle class used to store color within its class, i thought can we make it more general so i make vertex class in case i want to expand class but you see everything you see is triangle but still store color in vertex make work easier and its make more sense 

## Known limitations

<!-- Be honest: triangles partly behind the camera are skipped, flat shading only, etc. -->

- Triangles partly behind the camera are skipped
- Flat shading only
- Cannot read vertex normal and vertex texture
- Frame per file
- Handle by CPU 
