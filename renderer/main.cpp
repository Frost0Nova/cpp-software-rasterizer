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

    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++)
        {
            //vec3 color = {i / ((float)height - 1) , j / ((float)width - 1) , 0};
            vec3 color = {0 , 0 , 0};

            setBuffer(j , i , buffer , color , height , width);
        }     
    }

    float ax , ay , bx , by , cx , cy; std::cin >> ax >> ay >> bx >> by >> cx >> cy;
    triangle t = {{ax , ay} , {bx , by} , {cx , cy}};
    
    out << "P3" << '\n';
    out << width << ' ' << height << '\n';
    out << "255" << '\n';

    fillTriangle(t , buffer , height , width);

    int k = 0;

    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++)
        {
            auto temp = down(buffer[k++] * 255);
            out << temp << ' ';
        }
        out << '\n';
    }
}