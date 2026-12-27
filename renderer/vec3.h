#ifndef VEC3_H
#define VEC3_H

#include <iostream>
#include <cmath>
#include <sstream>

class vec3  // a 3D vector class
{
    public:

    float x , y , z;
    vec3() : x(0.0f) , y(0.0f) , z(0.0f) {};
    vec3(const float& a , const float& b , const float& c) : x(a) , y(b) , z(c) {};
    vec3(const vec3& other) : x(other.x) ,  y(other.y) , z(other.z) {};

    vec3 operator+ (const vec3& other) const
    {
        vec3 temp;
        temp.x = x + other.x; temp.y = y + other.y; temp.z = z + other.z;
        return temp;
    }

    vec3 operator- (const vec3& other) const
    {
        vec3 temp;
        temp.x = x - other.x; temp.y = y - other.y; temp.z = z - other.z;
        return temp;
    }

    vec3 operator* (const float& scaler) const
    {
        vec3 temp;
        temp.x = x * scaler; temp.y = y * scaler; temp.z = z * scaler;
        return temp;
    }

    friend std::ostream& operator<<(std::ostream& os , const vec3& a)
    {
        os << a.x << ' ' << a.y << ' ' << a.z;
        return os;
    }

    float length() const
    {
        return std::sqrt(x * x + y * y + z * z);
    }

    vec3 normalize() const
    {
        vec3 temp;
        float s = length();

        if (s == 0.0f) return vec3(0.0f , 0.0f , 0.0f);

        temp = *this * (1.0f / s);
        return temp;
    }

};

#pragma once

inline vec3 operator*(const float& scaler , const vec3& a)
{
    return a * scaler;
}

inline float dot(const vec3& a , const vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline vec3 cross(const vec3& a , const vec3& b)
{
    vec3 temp;
    temp.x = a.y * b.z - a.z * b.y;
    temp.y = a.z * b.x - a.x * b.z;
    temp.z = a.x * b.y - a.y * b.x;
    return temp;
}

inline vec3 makeVec3(const vec3& a , const vec3& b)
{
    vec3 temp;
    temp.x = b.x - a.x;
    temp.y = b.y - a.y;
    temp.z = b.z - a.z;
    return temp;
}


#endif