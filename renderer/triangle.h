#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "vec2.h"
#include "vertex.h"
#include <algorithm>
#include <cmath>

class triangle // a triangle already in screen space (x, y in pixels; z is the depth value 1 - 1/z, 0 = near)
{
    public:
    vertex vertices[3];
    vec2 edges[3];  // store in counter clock-wise order
    
    triangle()
    {
        vertices[0] = vertex(); vertices[1] = vertex(); vertices[2] = vertex();

        makeEdges();
    }

    // The constructor orders the corners and caches the edges, so don't edit vertices afterward
    triangle(const vertex& o_a , const vertex& o_b , const vertex& o_c)
    {
        vertices[0] = o_a; vertices[1] = o_b; vertices[2] = o_c;

        if (signedArea() < 0) swapSigned();

        makeEdges();
    }

    triangle(const triangle& other)
    {
        vertices[0] = other.vertices[0]; vertices[1] = other.vertices[1]; vertices[2] = other.vertices[2];

        edges[0] = other.edges[0]; edges[1] = other.edges[1]; edges[2] = other.edges[2];
    }

    void makeEdges()
    {
        for (size_t i = 0; i < 3; i++)
        {
            vec3 base = makeVec3(vertices[i].pos , vertices[(i + 1) % 3].pos);
            edges[i] = {base.x , base.y};
        }
    }

    float signedArea() const
    {
        vec2 t0 = {vertices[0].pos.x , vertices[0].pos.y};
        vec2 t1 = {vertices[1].pos.x , vertices[1].pos.y};
        vec2 t2 = {vertices[2].pos.x , vertices[2].pos.y};

        return cross2D(t1 - t0 , t2 - t0);
    }

    void swapSigned()
    {
        std::swap(vertices[1] , vertices[2]);
    }

    vec2 min_tri() const
    {
        vec2 temp;
        temp.x = std::floor(std::min(vertices[0].pos.x , std::min(vertices[1].pos.x , vertices[2].pos.x)));
        temp.y = std::floor(std::min(vertices[0].pos.y , std::min(vertices[1].pos.y , vertices[2].pos.y)));
        return temp;
    }

    vec2 max_tri() const
    {
        vec2 temp;
        temp.x = std::ceil(std::max(vertices[0].pos.x , std::max(vertices[1].pos.x , vertices[2].pos.x)));
        temp.y = std::ceil(std::max(vertices[0].pos.y , std::max(vertices[1].pos.y , vertices[2].pos.y)));
        return temp;
    }

    std::pair <vec2 ,vec2> boundingBox() const
    {
        return {min_tri() , max_tri()};
    }

    bool contain(const vec2& p) const
    {
        for (size_t i = 0; i < 3; i++)
        {
            vec2 base = edges[i];
            vec2 temp = {vertices[i].pos.x , vertices[i].pos.y};
            vec2 point = makeVec2(temp, p);

            float dic = cross2D(base , point);

            if (dic < 0) return false;
            else if (dic == 0 && edges[i].y == 0 && edges[i].x < 0) return false;
            else if (dic == 0 && edges[i].y > 0) return false;
        }
        
        return true;
    }

    vec3 barycentric(const vec2& p) const
    {
        float wA , wG , wB;
        float size = signedArea(); 

        vec2 t0 = {vertices[0].pos.x , vertices[0].pos.y};
        vec2 t1 = {vertices[1].pos.x , vertices[1].pos.y};
        vec2 t2 = {vertices[2].pos.x , vertices[2].pos.y};

        wA = ((cross2D(edges[1] , makeVec2(t1 , p)) / size));   // ratio of each cornor
        wG = ((cross2D(edges[2] , makeVec2(t2 , p)) / size));   
        wB = ((cross2D(edges[0] , makeVec2(t0 , p)) / size));   

        return vec3(wA , wG , wB);
    }

    vec3 interpolate(const vec3& w) const   
    {
        return {w.x * vertices[0].color + w.y * vertices[1].color + w.z * vertices[2].color};
    }

    float depthCheck(const vec3& w) const   
    {
        return w.x * vertices[0].pos.z + w.y * vertices[1].pos.z + w.z * vertices[2].pos.z;
    }
};

#endif