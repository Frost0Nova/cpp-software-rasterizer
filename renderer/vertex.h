#ifndef VERTEX_H
#define VERTEX_H

#include "vec3.h"

class vertex    // a class that hold position and color for every vectex
{
    public:
    vec3 pos;
    vec3 color;

    vertex()
    {
        pos = vec3();
        color = vec3();
    }

    vertex(const vec3& p , const vec3& c) : pos(p) , color(c) {};
    vertex(const vertex& other) : pos(other.pos) , color(other.color) {};
};

#endif