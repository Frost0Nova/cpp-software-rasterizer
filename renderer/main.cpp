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
    std::string path; std::cin >> path;
    float x , y , z; std::cin >> x >> y >> z;
    vec3 lightSource = {x , y , z}; 
    float theta; std::cin >> theta;
    mesh obj;

    if (!loadObj(path , obj)) {std::cerr << "could not open file\n"; return 1;} 

    auto bb = obj.boundingBox();
    vec3 center = vec3((bb.first.x + bb.second.x) / 2.0 , (bb.first.y + bb.second.y) / 2.0 , (bb.first.z + bb.second.z) / 2.0);
    
    int num = 0;
    float cur_theta = 0;

    while (cur_theta < 360)
    {
        std::ostringstream name;
        name << "frame" << std::setw(3) << std::setfill('0') << num << ".ppm";

        std::ofstream out(name.str());
        if (!out) {std::cerr << "could not open file\n"; return 1;}

        std::vector <vec3> buffer(height * width);
        std::vector <float> depth(height * width , 1);

        fillBlack(buffer , height , width);

        out << "P3" << '\n';
        out << width << ' ' << height << '\n';
        out << "255" << '\n';

        std::vector <vec3> temp_list = obj.v_list;
        std::vector <vec3> graySacle(obj.t_list.size() , vec3(1 , 1 , 1));

        for (size_t j = 0; j < temp_list.size(); j++)
        {
            temp_list[j] = temp_list[j] - center;
            temp_list[j] = rotateX(temp_list[j] , cur_theta * M_PI / 180.0);
            temp_list[j] = rotateY(temp_list[j] , cur_theta * M_PI / 180.0);
            temp_list[j] = rotateZ(temp_list[j] , cur_theta * M_PI / 180.0);
            temp_list[j] = temp_list[j] + center;
        }

        for (size_t j = 0; j < obj.t_list.size(); j++)
        {
            int a = obj.t_list[j].first.x , b = obj.t_list[j].first.y , c = obj.t_list[j].first.z;

            if (a > obj.v_list.size() - 1 || b > obj.v_list.size() - 1 || c > obj.v_list.size() - 1) continue;
            else if (temp_list[a].z <= 0 || temp_list[b].z <= 0 || temp_list[c].z <= 0) continue;

            triangle t = triangle({temp_list[a] , graySacle[j]} , {temp_list[b] , graySacle[j]} , {temp_list[c] , graySacle[j]});
            graySacle[j] = lighting(lightSource , t);
        }
            
        for (size_t j = 0; j < temp_list.size(); j++) if (!projected(temp_list[j] , height , width , temp_list[j])) continue;
        
        for (size_t j = 0; j < obj.t_list.size(); j++)
        {
            vertex p1 , p2 , p3;
            int a = obj.t_list[j].first.x , b = obj.t_list[j].first.y , c = obj.t_list[j].first.z;

            if (a > obj.v_list.size() - 1 || b > obj.v_list.size() - 1 || c > obj.v_list.size() - 1) continue;
            else if (temp_list[a].z <= 0 || temp_list[b].z <= 0 || temp_list[c].z <= 0) continue;

            p1.pos = temp_list[a]; p2.pos = temp_list[b]; p3.pos = temp_list[c];
            p1.color = graySacle[j]; p2.color = graySacle[j]; p3.color = graySacle[j];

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

        num++;
        cur_theta += theta;
    } 
}