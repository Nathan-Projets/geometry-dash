#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include <math.h>

/**************************
 ****** MATH STRUCTS ******
 **************************/

struct Vec2
{
    float x;
    float y;
};

Vec2 operator+(Vec2 a, Vec2 b)
{
    return Vec2{a.x + b.x, a.y + b.y};
}

Vec2 operator+(Vec2 a, float scalar)
{
    return Vec2{a.x + scalar, a.y + scalar};
}

Vec2 operator-(Vec2 a, Vec2 b)
{
    return Vec2{a.x - b.x, a.y - b.y};
}

Vec2 operator-(Vec2 a, float scalar)
{
    return Vec2{a.x - scalar, a.y - scalar};
}

Vec2 operator*(Vec2 a, Vec2 b)
{
    return Vec2{a.x * b.x, a.y * b.y};
}

Vec2 operator*(Vec2 a, float scalar)
{
    return Vec2{a.x * scalar, a.y * scalar};
}

Vec2 operator/(Vec2 a, float scalar)
{
    return Vec2{a.x / scalar, a.y / scalar};
}

bool operator==(Vec2 a, Vec2 b)
{
    return (a.x == b.x && a.y == b.y);
}

struct Vec3
{
    float x;
    float y;
    float z;
};

Vec3 operator+(Vec3 a, Vec3 b)
{
    return Vec3{a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3 operator+(Vec3 a, float scalar)
{
    return Vec3{a.x + scalar, a.y + scalar, a.z + scalar};
}

Vec3 operator-(Vec3 a, Vec3 b)
{
    return Vec3{a.x - b.x, a.y - b.y, a.z - b.z};
}

Vec3 operator-(Vec3 a, float scalar)
{
    return Vec3{a.x - scalar, a.y - scalar, a.z - scalar};
}

Vec3 operator*(Vec3 a, Vec3 b)
{
    return Vec3{a.x * b.x, a.y * b.y, a.z * b.z};
}

Vec3 operator*(Vec3 a, float scalar)
{
    return Vec3{a.x * scalar, a.y * scalar, a.z * scalar};
}

Vec3 operator/(Vec3 a, float scalar)
{
    return Vec3{a.x / scalar, a.y / scalar, a.z / scalar};
}

bool operator==(Vec3 a, Vec3 b)
{
    return (a.x == b.x && a.y == b.y && a.z == b.z);
}

struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

Vec4 operator+(Vec4 a, Vec4 b)
{
    return Vec4{a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
}

Vec4 operator+(Vec4 a, float scalar)
{
    return Vec4{a.x + scalar, a.y + scalar, a.z + scalar, a.w + scalar};
}

Vec4 operator-(Vec4 a, Vec4 b)
{
    return Vec4{a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
}

Vec4 operator-(Vec4 a, float scalar)
{
    return Vec4{a.x - scalar, a.y - scalar, a.z - scalar, a.w - scalar};
}

Vec4 operator*(Vec4 a, Vec4 b)
{
    return Vec4{a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w};
}

Vec4 operator*(Vec4 a, float scalar)
{
    return Vec4{a.x * scalar, a.y * scalar, a.z * scalar, a.w * scalar};
}

Vec4 operator/(Vec4 a, float scalar)
{
    return Vec4{a.x / scalar, a.y / scalar, a.z / scalar, a.w / scalar};
}

bool operator==(Vec4 a, Vec4 b)
{
    return (a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w);
}

#endif