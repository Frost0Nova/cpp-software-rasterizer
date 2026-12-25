#ifndef MESH_H
#define MESH_H

#include <vector>
#include <utility>
#include <algorithm>
#include "vec3.h"

class mesh  // a class that hold vertices and triangle to make an object
{
    public:
    std::vector <vec3> v_list;
    std::vector <std::pair <vec3 , vec3>> t_list; // run 0 to n

    std::pair <vec3 , vec3> boundingBox()
    {
        float max_x = v_list[0].x , max_y = v_list[0].y , max_z = v_list[0].z
            , min_x = v_list[0].x , min_y = v_list[0].y , min_z = v_list[0].z;

        for (size_t i = 1; i < v_list.size(); i++)
        {
            max_x = std::max(max_x , v_list[i].x);
            max_y = std::max(max_y , v_list[i].y);
            max_z = std::max(max_z , v_list[i].z);

            min_x = std::min(min_x , v_list[i].x);
            min_y = std::min(min_y , v_list[i].y);
            min_z = std::min(min_z , v_list[i].z);
        }
        
        return {vec3(min_x , min_y , min_z) , vec3(max_x , max_y , max_z)};
    }
};

#endif