#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include <math.h>

/**************************
 ****** MATH STRUCTS ******
 **************************/

struct IVec2
{
    int x;
    int y;
};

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

/**************************
 ******* DEBUGGING ********
 **************************/

enum TextColor
{
    TEXT_COLOR_BLACK,
    TEXT_COLOR_RED,
    TEXT_COLOR_GREEN,
    TEXT_COLOR_YELLOW,
    TEXT_COLOR_BLUE,
    TEXT_COLOR_MAGENTA,
    TEXT_COLOR_CYAN,
    TEXT_COLOR_WHITE,
    TEXT_COLOR_BRIGHT_BLACK,
    TEXT_COLOR_BRIGHT_RED,
    TEXT_COLOR_BRIGHT_GREEN,
    TEXT_COLOR_BRIGHT_YELLOW,
    TEXT_COLOR_BRIGHT_BLUE,
    TEXT_COLOR_BRIGHT_MAGENTA,
    TEXT_COLOR_BRIGHT_CYAN,
    TEXT_COLOR_BRIGHT_WHITE,
    TEXT_COLOR_COUNT
};

template <typename... Args>
void _log(char *prefix, char *msg, TextColor textColor, Args... args)
{
    static char *TextColorTable[TEXT_COLOR_COUNT] =
        {
            "\x1b[30m", // TEXT_COLOR_BLACK
            "\x1b[31m", // TEXT_COLOR_RED
            "\x1b[32m", // TEXT_COLOR_GREEN
            "\x1b[33m", // TEXT_COLOR_YELLOW
            "\x1b[34m", // TEXT_COLOR_BLUE
            "\x1b[35m", // TEXT_COLOR_MAGENTA
            "\x1b[36m", // TEXT_COLOR_CYAN
            "\x1b[37m", // TEXT_COLOR_WHITE
            "\x1b[90m", // TEXT_COLOR_BRIGHT_BLACK
            "\x1b[91m", // TEXT_COLOR_BRIGHT_RED
            "\x1b[92m", // TEXT_COLOR_BRIGHT_GREEN
            "\x1b[93m", // TEXT_COLOR_BRIGHT_YELLOW
            "\x1b[94m", // TEXT_COLOR_BRIGHT_BLUE
            "\x1b[95m", // TEXT_COLOR_BRIGHT_MAGENTA
            "\x1b[96m", // TEXT_COLOR_BRIGHT_CYAN
            "\x1b[97m", // TEXT_COLOR_BRIGHT_WHITE
        };

    char formatBuffer[8192] = {};
    sprintf(formatBuffer, "%s %s %s \033[0m", TextColorTable[textColor], prefix, msg);

    char textBuffer[8912] = {};
    sprintf(textBuffer, formatBuffer, args...);

    puts(textBuffer);
}

#define SM_TRACE(msg, ...) _log("TRACE: ", msg, TEXT_COLOR_GREEN, ##__VA_ARGS__);
#define SM_WARN(msg, ...) _log("WARN: ", msg, TEXT_COLOR_YELLOW, ##__VA_ARGS__);
#define SM_ERROR(msg, ...) _log("ERROR: ", msg, TEXT_COLOR_RED, ##__VA_ARGS__);

#define SM_ASSERT(x, msg, ...)            \
    {                                     \
        if (!(x))                         \
        {                                 \
            SM_ERROR(msg, ##__VA_ARGS__); \
            DEBUG_BREAK();                \
            SM_ERROR("Assertion HIT!")    \
        }                                 \
    }

#endif
