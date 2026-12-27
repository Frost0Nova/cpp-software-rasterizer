#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include "raster.h"

void savePPM(const std::string& filename , const std::vector<vec3>& buffer , int& height , int& width);
    // save buffer to a file and it into ouput

void line(int& height , int& width);
    // a func when want to draw line 
    
void tri(int& height , int& width);
    // a func when want to deaw triangle

void render(int& height , int& width);
    // a func when want to render an object 


int main()
{
    int height , width; std::cin >> height >> width; 
    std::string mode; std::cin >> mode;

    if (mode == "line") line(height , width);
    else if (mode == "triangle") tri(height , width);
    else if (mode == "render") render(height , width);
}

void savePPM(const std::string& filename , const std::vector<vec3>& buffer , int& height , int& width)
{
    std::ofstream out(filename);
    if (!out) { std::cerr << "could not open file\n"; return; }

    out << "P3\n" << width << ' ' << height << "\n255\n";

    int nx = 0;

    for (int j = 0; j < height; j++)
    {
        for (int k = 0; k < width; k++)
        {
            auto temp = rgb_clamp(buffer[nx++] * 255);
            out << temp << ' ';
        }
        out << '\n';
    }
}

void line(int& height , int& width)
{
    std::vector <vec3> buffer(height * width);

    int x1 , y1 , x2 , y2; std::cin >> x1 >> y1 >> x2 >> y2;

    drawLine(x1 , y1 , x2 , y2 , buffer , height , width);

    savePPM("drawLine.PPM" , buffer , height , width);
}

void tri(int& height , int& width)
{
    std::vector <vec3> buffer(height * width);
    std::vector <float> depth(height * width , 1);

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

    savePPM("triangle.PPM" , buffer , height , width);
}

void render(int& height , int& width)
{
    std::string path; std::cin >> path;
    float x , y , z; std::cin >> x >> y >> z;
    vec3 lightSource = {x , y , z}; 
    float theta; std::cin >> theta;
    mesh obj;

    if (!loadObj(path , obj)) {std::cerr << "could not open file\n"; return;}

    auto bb = obj.boundingBox();
    vec3 center = vec3((bb.first.x + bb.second.x) / 2.0f , (bb.first.y + bb.second.y) / 2.0f , (bb.first.z + bb.second.z) / 2.0f);
    float size = std::max((bb.second.x - bb.first.x) / 2.0f , std::max((bb.second.y - bb.first.y) / 2.0f , (bb.second.z + bb.first.z) / 2.0f)) / 2.0f;
    
    int num = 0;
    float cur_theta = 0;

    while (cur_theta < 360)
    {
        std::ostringstream name;
        name << "frame" << std::setw(3) << std::setfill('0') << num << ".ppm";

        std::ofstream out(name.str());
        if (!out) {std::cerr << "could not open file\n"; return;}

        std::vector <vec3> buffer(height * width);
        std::vector <float> depth(height * width , 1);

        fillBlack(buffer , height , width);

        std::vector <vec3> temp_list = obj.v_list;
        std::vector <vec3> graySacle(obj.t_list.size() , vec3(1.0f , 1.0f , 1.0f));

        for (size_t j = 0; j < temp_list.size(); j++)
        {
            temp_list[j] = temp_list[j] - center;
            temp_list[j] = rotateX(temp_list[j] , cur_theta * M_PI / 180.0f);
            temp_list[j] = rotateY(temp_list[j] , cur_theta * M_PI / 180.0f);
            temp_list[j] = rotateZ(temp_list[j] , cur_theta * M_PI / 180.0f);
            if (size != 0) temp_list[j] = temp_list[j] * (1.0f / size);
            temp_list[j] = temp_list[j] + center; temp_list[j].z = temp_list[j].z + 5.0f;   //offset depth
        }

        for (size_t j = 0; j < obj.t_list.size(); j++)
        {
            int a = obj.t_list[j].first.x , b = obj.t_list[j].first.y , c = obj.t_list[j].first.z;

            if (a > obj.v_list.size() - 1 || b > obj.v_list.size() - 1 || c > obj.v_list.size() - 1) continue;
            else if (temp_list[a].z <= 0 || temp_list[b].z <= 0 || temp_list[c].z <= 0) continue;

            triangle t = triangle({temp_list[a] , graySacle[j]} , {temp_list[b] , graySacle[j]} , {temp_list[c] , graySacle[j]});
                // make all vertex in triangle valid with contructer in class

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

        savePPM(name.str() , buffer , height , width);

        num++;
        cur_theta += theta;
    }
}