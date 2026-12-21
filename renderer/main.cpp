#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include "raster.h"

int main()
{
    int height , width; std::cin >> height >> width;

    int n , m; std::cin >> n >> m;
    float theta; std::cin >> theta;
    mesh obj;

    for (size_t j = 0; j < n; j++)
    {
        float x , y , z; std::cin >> x >> y >> z;
        obj.v_list.push_back({x , y , z});
    }
        
    for (size_t j = 0; j < m; j++)
    {
        float t1 , t2 , t3 , c1 , c2 , c3;
        std::cin >> t1 >> t2 >> t3 >> c1 >> c2 >> c3;
        obj.t_list.push_back({{t1 , t2 , t3} , {c1 , c2 , c3}});
    }

    auto bb = obj.boundingBox();
    vec3 center = vec3((bb.first.x + bb.second.x) / 2.0 , (bb.first.y + bb.second.y) / 2.0 , (bb.first.z + bb.second.z) / 2.0);
    
    int i = 0;
    float cur_theta = 0;

    while (cur_theta < 360)
    {
        std::ostringstream name;
        name << "frame" << std::setw(3) << std::setfill('0') << i << ".ppm";

        std::ofstream out(name.str());
        if (!out) {std::cerr << "could not open file\n"; return 1;}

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

        obj.temp_list = obj.v_list;

        for (size_t j = 0; j < obj.temp_list.size(); j++)
        {
            obj.temp_list[j] = obj.temp_list[j] - center;
            obj.temp_list[j] = rotateY(rotateX(obj.temp_list[j] , cur_theta * M_PI / 180.0) , cur_theta * M_PI / 180.0);
            obj.temp_list[j] = rotateZ(obj.temp_list[j] , cur_theta * M_PI / 180.0);
            obj.temp_list[j] = obj.temp_list[j] + center;

            if (!projected(obj.temp_list[j] , height , width , obj.temp_list[j])) continue;
        }

        for (size_t j = 0; j < obj.t_list.size(); j++)
        {
            vertex p1 , p2 , p3;
            int a = obj.t_list[j].first.x , b = obj.t_list[j].first.y , c = obj.t_list[j].first.z;

            if (a > obj.v_list.size() - 1 || b > obj.v_list.size() - 1 || c > obj.v_list.size() - 1) continue;
            else if (obj.temp_list[a].z <= 0 || obj.temp_list[b].z <= 0 || obj.temp_list[c].z <= 0) continue;

            p1.pos = obj.temp_list[a]; p2.pos = obj.temp_list[b]; p3.pos = obj.temp_list[c];
            p1.color = obj.t_list[j].second; p2.color = obj.t_list[j].second; p3.color = obj.t_list[j].second;

            triangle t = triangle(p1 , p2 , p3);

            fillTriangle(t , buffer , height , width , depth);
        }
        
        int nx = 0;

        for (size_t j = 0; j < height; j++)
        {
            for (size_t k = 0; k < width; k++)
            {
                auto temp = rgb_clamp(buffer[nx++] * 255);
                out << temp << ' ';
            }
            out << '\n';
        }

        i++;
        cur_theta += theta;
    } 
}