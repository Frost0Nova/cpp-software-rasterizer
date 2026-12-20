#ifndef MESH_H
#define MESH_H

#include <vector>
#include "vec3.h"

class mesh
{
    public:
    std::vector <vec3> v_list;
    std::vector <std::pair <vec3 , vec3>> t_list;
};

#endif