#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <algorithm>
#include "raster.h"

int main()
{
    std::ofstream out("image.ppm");

    if (!out) { std::cerr << "could not open file\n"; return 1; }

    int height , width; std::cin >> height >> width;
    std::vector <vec3> buffer(height * width);
    std::vector <float> depth(height * width , 1);

    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++)
        {
            vec3 color = {0 , 0 , 0};

            setBuffer(j , i , buffer , color , height , width);
        }     
    }
    
    out << "P3" << '\n';
    out << width << ' ' << height << '\n';
    out << "255" << '\n';

    for (size_t i = 0; i < 1; i++)
    {
        vertex p[3];
        vertex t[3];

        int j = 0;

        while (j < 3)
        {
            float x , y , z;
            float c1 , c2 , c3;

            std::cin >> x >> y >> z;
            std::cin >> c1 >> c2 >> c3;

            p[j] = vertex({x , y , z} , {c1 , c2 , c3});
            if (!projected(p[j] , height , width , t[j])) continue;
            j++;
        }
        
        triangle tri = triangle(t[0] , t[1] , t[2]);
        
        fillTriangle(tri , buffer , height , width , depth);
    }
    
    int k = 0;

    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++)
        {
            auto temp = rgb_clamp(buffer[k++] * 255);
            out << temp << ' ';
        }
        out << '\n';
    }
}