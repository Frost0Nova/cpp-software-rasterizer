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

    int n , m , k; std::cin >> n;

    for (size_t i = 0; i < n; i++)
    {
        mesh obj;
        std::cin >> m >> k;

        for (size_t j = 0; j < m; j++)
        {
            float x , y , z; std::cin >> x >> y >> z;
            vertex p;
            if (!projected({{x , y , z} , vec3()} , height , width , p)) {j--; continue;}
            obj.v_list.push_back({p.pos.x , p.pos.y , p.pos.z});
        }
        
        for (size_t j = 0; j < k; j++)
        {
            float t1 , t2 , t3 , c1 , c2 , c3;
            std::cin >> t1 >> t2 >> t3 >> c1 >> c2 >> c3;
            obj.t_list.push_back({{t1 , t2 , t3} , {c1 , c2 , c3}});
        }
        
        for (size_t j = 0; j < k; j++)
        {
            vertex p1 , p2 , p3;
            int a = obj.t_list[j].first.x , b = obj.t_list[j].first.y , c = obj.t_list[j].first.z;

            if (a > k || b > k || c > k) continue;

            p1.pos = obj.v_list[a]; p2.pos = obj.v_list[b]; p3.pos = obj.v_list[c];
            p1.color = obj.t_list[j].second; p2.color = obj.t_list[j].second; p3.color = obj.t_list[j].second;

            triangle t = triangle(p1 , p2 , p3);

            fillTriangle(t , buffer , height , width , depth);
        }
    }
    
    int nx = 0;

    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++)
        {
            auto temp = rgb_clamp(buffer[nx++] * 255);
            out << temp << ' ';
        }
        out << '\n';
    }
}