#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "vec2.h"
#include <algorithm>
#include <cmath>

class triangle
{
    public:
    vec2 vertices[3];
    vec2 edges[3]; 
    
    triangle()
    {
        vertices[0] = vec2(); vertices[1] = vec2(); vertices[2] = vec2();

        makeEdges();
    }
    
    triangle(const vec2& o_a , const vec2& o_b , const vec2& o_c)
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
            vec2 base = makeVector(vertices[i] , vertices[(i + 1) % 3]);
            edges[i] = base;
        }
    }

    int signedArea() const
    {
        return cross2D(vertices[1] - vertices[0] , vertices[2] - vertices[0]);
    }

    void swapSigned() 
    {
        std::swap(vertices[1] , vertices[2]);
    }

    vec2 min_tri() const
    {
        vec2 temp;
        temp.x = std::floor(std::min(vertices[0].x , std::min(vertices[1].x , vertices[2].x)));
        temp.y = std::floor(std::min(vertices[0].y , std::min(vertices[1].y , vertices[2].y)));
        return temp;
    }

    vec2 max_tri() const
    {
        vec2 temp;
        temp.x = std::ceil(std::max(vertices[0].x , std::max(vertices[1].x , vertices[2].x)));
        temp.y = std::ceil(std::max(vertices[0].y , std::max(vertices[1].y , vertices[2].y)));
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
            vec2 point = makeVector(vertices[i] , p);

            float dic = cross2D(base , point);

            if (dic <= 0) return false;
        }
        
        return true;
    }

    vec3 barycentric(const vec2& p) const
    {
        float wA , wG , wB;
        int size = signedArea(); 

        wA = cross2D(edges[1] , makeVector(vertices[1] , p)) / size;
        wG = cross2D(edges[2] , makeVector(vertices[2] , p)) / size;
        wB = cross2D(edges[0] , makeVector(vertices[0] , p)) / size;

        // std::cout << wA << ' ' << wG << ' ' << wB << '\n';

        return vec3(wA , wG , wB);
    }
};

#endif