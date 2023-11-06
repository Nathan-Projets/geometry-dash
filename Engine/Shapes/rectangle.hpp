#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#include <math.h>
#endif


#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "orthographic_camera.hpp"
#include "texture.hpp"
#include "shader.hpp"
#include "utilities.hpp"

class Rect
{
public:
    Rect(Shader &shader);
    ~Rect();

    void Draw(OrthographicCamera &camera);

private:
    Shader shader;
    unsigned int VAO;
    std::vector<float> Vertices;
    void initRenderData();

public:
    glm::vec2 Size, Position;
    glm::vec3 Color;
    float Rotation, Border;
};

#endif