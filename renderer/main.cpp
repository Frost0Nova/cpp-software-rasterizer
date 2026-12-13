#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <algorithm>
#include "vec3.h"

void setBuffer(int x , int y , std::vector <vec3>& buffer , vec3& color , int& height , int& width)
{
    if (x < 0 || x >= width) return;
    else if (y < 0 || y >= height) return;

    int pos = (y * width) + x;

    buffer[pos] = color;
}

vec3 down(vec3 rgb)
{
    vec3 temp;
    temp.x = (int)std::clamp(rgb.x , (float)0 , (float)255);
    temp.y = (int)std::clamp(rgb.y , (float)0 , (float)255);
    temp.z = (int)std::clamp(rgb.z , (float)0 , (float)255);
    return temp;
}

void drawLine1(int x1 , int y1 , int x2 , int y2 , std::vector <vec3>& buffer , int& height , int& width)
{
    bool steep = std::abs(y2 - y1) > std::abs(x2 - x1);
    if (steep) {std::swap(x1 , y1); std::swap(x2 , y2);}

    std::pair <int , int> p1 = {x1 , y1} , p2 = {x2 , y2};
    std::pair <int , int> str = std::min(p1 , p2) , end = std::max(p1 , p2);

    float m = x2 - x1 != 0 ? ((float)y2 - y1) / ((float)x2 - x1) : 0;

    float error = 0;
    int y = str.second;
    vec3 color = {1 , 1 , 1};

    for (int x = str.first; x <= end.first; x++)
    {
        float error_nx = error + m;

        //std::cout << error << ' ';

        if (steep) setBuffer(y , x , buffer , color , height , width);
        else setBuffer(x , y , buffer , color , height , width);

        y += std::round(error_nx);
        error = (error_nx) - std::round(error_nx);
    }
}

void drawLine2(int x1 , int y1 , int x2 , int y2 , std::vector <vec3>& buffer , int& height , int& width)
{
    bool steep = std::abs(y2 - y1) > std::abs(x2 - x1);
    if (steep) {std::swap(x1 , y1); std::swap(x2 , y2);}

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

int main()
{
    std::ofstream out("image2.ppm");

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

    int x1 , y1 , x2 , y2; std::cin >> x1 >> y1 >> x2 >> y2;

    drawLine2(x1 , y1 , x2 , y2 , buffer , height , width);
    drawLine1(x1 , y1 , x2 , y2 , buffer , height , width);

    out << "P3" << '\n';
    out << width << ' ' << height << '\n';
    out << "255" << '\n';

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