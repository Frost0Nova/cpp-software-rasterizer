#ifndef VEC2_H
#define VEC2_H

#include <iostream>
#include <cmath>
#include <sstream>

class vec2  // a 2D vector class
{
    public:

    float x , y;
    vec2() : x(0.0f) , y(0.0f) {};
    vec2(const float& a , const float& b) : x(a) , y(b) {};
    vec2(const vec2& other) : x(other.x) ,  y(other.y) {};

    vec2 operator+ (const vec2& other) const
    {
        vec2 temp;
        temp.x = x + other.x; temp.y = y + other.y;
        return temp;
    }

    vec2 operator- (const vec2& other) const
    {
        vec2 temp;
        temp.x = x - other.x; temp.y = y - other.y;
        return temp;
    }

    vec2 operator* (const float& scaler) const
    {
        vec2 temp;
        temp.x = x * scaler; temp.y = y * scaler;
        return temp;
    }

    friend std::ostream& operator<<(std::ostream& os , const vec2& a)
    {
        os << a.x << ' ' << a.y;
        return os;
    }

    float length() const
    {
        return std::sqrt(x * x + y * y);
    }

    vec2 normalize() const
    {
        vec2 temp;
        float s = length();

        if (s == 0.0f) return vec2(0.0f , 0.0f);

        temp = *this * (1.0f / s);
        return temp;
    }

};

#pragma once

inline vec2 operator*(const float& scaler , const vec2& a)
{
    return a * scaler;
}

inline float dot(const vec2& a , const vec2& b)
{
    return a.x * b.x + a.y * b.y;
}

inline float cross2D(const vec2& a , const vec2& b) // an area of parallelogram
{
    return a.x * b.y - a.y * b.x;
}

inline vec2 makeVec2(const vec2& a , const vec2& b)
{
    vec2 temp;
    temp.x = b.x - a.x;
    temp.y = b.y - a.y;
    return temp;
}


#endif