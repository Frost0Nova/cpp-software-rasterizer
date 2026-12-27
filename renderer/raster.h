#ifndef RASTER_H
#define RASTER_H

#include "vec3.h"
#include "vec2.h"
#include "triangle.h"
#include "vertex.h"
#include "mesh.h"
#include <algorithm>
#include <vector>
#include <cmath>

#pragma once

float tolerance = 1e-6;

inline void setBuffer(int x , int y , std::vector <vec3>& buffer , vec3& color , int& height , int& width)
{
    if (x < 0 || x >= width) return;
    else if (y < 0 || y >= height) return;

    int pos = (y * width) + x;

    buffer[pos] = color;
}

inline void setDepth(int x , int y , std::vector <float>& buffer , float& depth, int& height , int& width)
{
    if (x < 0 || x >= width) return;
    else if (y < 0 || y >= height) return;

    int pos = (y * width) + x;

    buffer[pos] = depth;
}

inline vec3 rgb_clamp(vec3 rgb)
{
    vec3 temp;
    temp.x = (int)std::clamp(rgb.x , (float)0 , (float)255);
    temp.y = (int)std::clamp(rgb.y , (float)0 , (float)255);
    temp.z = (int)std::clamp(rgb.z , (float)0 , (float)255);
    return temp;
}

inline void drawLine(int x1 , int y1 , int x2 , int y2 , std::vector <vec3>& buffer , int& height , int& width)
{
    bool steep = std::abs(y2 - y1) > std::abs(x2 - x1);
    if (steep) {std::swap(x1 , y1); std::swap(x2 , y2);}    // swap x and y of two endpoint , which make it not steep
                                                            // but have to swap back

    std::pair <int , int> p1 = {x1 , y1} , p2 = {x2 , y2};
    std::pair <int , int> str = std::min(p1 , p2) , end = std::max(p1 , p2);

    int m = x2 - x1 != 0 ? 2 * (end.second - str.second): 0;

    int error = 0;
    int sign = (m >= 0) - (m <= 0);
    int y = str.second;
    int threshold = std::abs(x2 - x1);
    int dx2 = 2 * std::abs(x2 - x1) * sign;
    vec3 color = {1 , 1 , 1};

    for (int x = str.first; x <= end.first; x++)
    {
        if (steep) setBuffer(y , x , buffer , color , height , width);
        else setBuffer(x , y , buffer , color , height , width);

        error += m;

        int stepTaken = (error >= threshold) - (-error >= threshold);

        if (std::abs(stepTaken)) {y += stepTaken; error -= dx2;}
    }
    
}

inline void fillBlack(std::vector <vec3>& buffer , int& height , int& width)
{
    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++)
        {
            vec3 color = {0 , 0 , 0};

            setBuffer(j , i , buffer , color , height , width);
        }     
    }
}

inline void fillTriangle(triangle& t , std::vector <vec3>& buffer , int& height , int& width , std::vector <float>& depth)
{
    std::pair <vec2 , vec2> bound = t.boundingBox();
    vec2 MIN = bound.first , MAX = bound.second;

    if (MAX.x < 0 || MAX.y < 0) return;
    else if (MIN.x > width - 1 || MIN.y > height - 1) return;
    else if (t.signedArea() == 0) return;

    MIN.x = std::clamp(MIN.x , (float)0 , (float)(width - 1));
    MIN.y = std::clamp(MIN.y , (float)0 , (float)(height - 1));
    MAX.x = std::clamp(MAX.x , (float)0 , (float)(width - 1));
    MAX.y = std::clamp(MAX.y , (float)0 , (float)(height - 1));

    for (int i = MIN.y; i <= MAX.y; i++)
    {
        for (int j = MIN.x; j <= MAX.x; j++)
        {
            if (t.contain({(j + 0.5f), (float)(i + 0.5f)}))    // test for the center of pixel, not egde
            {
                vec3 w = t.barycentric({(j + 0.5f) , (i + 0.5f)});
                float z = t.depthCheck(w);

                if (z > depth[i * width + j]) continue;
                else if (std::abs(z - depth[i * width + j]) <= tolerance) continue; // for float numbers error

                vec3 color = t.interpolate(w);
            
                setBuffer(j , i , buffer , color , height , width);
                setDepth(j , i , depth , z , height , width);
            }
        }
    }
}

inline bool projected(const vertex& v , const int& height , const int& width , vertex& p)
{
    if (v.pos.z <= 0) return false;

    p = v;
    p.pos.x = (p.pos.x / p.pos.z * height / 2.0f) + width / 2.0f;
    p.pos.y = (-1.0f * p.pos.y / p.pos.z * height / 2.0f) + height / 2.0f;
    p.pos.z = 1.0f - (1.0f / p.pos.z);    // 1 / z tell you how vertex will shrink which can be way to tell how deep is it

    return true;
}

inline bool projected(const vec3& v , const int& height , const int& width , vec3& p) // projecting but with vec3
{
    if (v.z <= 0) return false;

    p = v;
    p.x = (p.x / p.z * height / 2.0f) + width / 2.0f;
    p.y = (-1.0f * p.y / p.z * height / 2.0f) + height / 2.0f;
    p.z = 1.0f - (1.0f / p.z);

    return true;
}

inline vec3 rotateX(const vec3& p , const float& theta)
{
    vec3 temp;
    temp.x = p.x;
    temp.y = (p.y * std::cosf(theta)) - (p.z * std::sinf(theta));
    temp.z = (p.y * std::sinf(theta)) + (p.z * std::cosf(theta));
    return temp;
}

inline vec3 rotateY(const vec3& p , const float& theta)
{
    vec3 temp;
    temp.x = (p.x * std::cosf(theta)) + (p.z * std::sinf(theta));
    temp.y = p.y;
    temp.z = (p.z * std::cosf(theta)) - (p.x * std::sinf(theta));
    return temp;
}

inline vec3 rotateZ(const vec3& p , const float& theta)
{
    vec3 temp;
    temp.x = (p.x * std::cosf(theta)) - (p.y * std::sinf(theta));
    temp.y = (p.x * std::sinf(theta)) + (p.y * std::cosf(theta));
    temp.z = p.z;
    return temp;
}

inline bool loadObj(const std::string& path, mesh& obj)
{
    std::ifstream in(path);          
    if (!in) return false;

    std::string line;
    while (std::getline(in, line))            
    {
        std::istringstream ss(line);          

        if (line == "") continue;

        std::string type;
        
        ss >> type;

        if (type == "v")
        {
            float x , y , z; ss >> x >> y >> z;
            obj.v_list.push_back(vec3(x , y , z));
        }
        else if (type == "f")
        {
            std::vector <int> temp;
            std::string cornor;

            while (ss >> cornor)
            {
                auto pos = cornor.find('/');
                int num;

                if (pos != std::string::npos) num = std::stoi(cornor.substr(0 , pos)) - 1; // minus 1 to make it work on mesh
                else num = std::stoi(cornor) - 1;   // ingore vt , vn for now, might build in future

                if (num < 0) continue;

                temp.push_back(num);
            }

            if (temp.size() < 3) continue;

            for (size_t i = 1; i < temp.size() - 1; i++)
            {
                obj.t_list.push_back({vec3(temp[0] , temp[i] , temp[i + 1]) , vec3(1.0f , 1.0f , 1.0f)});
            }
        }
    }

    return true;
}

inline vec3 lighting(const vec3& lightSource , const triangle& t)
{
    vec3 normal = cross(makeVec3(t.vertices[0].pos , t.vertices[2].pos) , makeVec3(t.vertices[0].pos , t.vertices[1].pos)).normalize();
    float w = std::clamp(dot(lightSource.normalize() , normal) , 0.0f , 1.0f);

    return vec3(w , w , w);
}

#endif