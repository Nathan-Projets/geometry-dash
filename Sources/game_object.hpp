#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "orthographic_camera.hpp"
#include "texture.hpp"
#include "sprite_renderer.hpp"

class GameObject
{
public:
    // object state
    glm::vec2 Position, Size, Velocity;
    glm::vec3 Color;
    float Rotation;

    // render state
    Texture2D Sprite;
    // constructor(s)
    GameObject();
    GameObject(glm::vec2 pos, glm::vec2 size, Texture2D sprite, glm::vec3 color = glm::vec3(1.0f), glm::vec2 velocity = glm::vec2(0.0f, 0.0f));
    // draw sprite
    virtual void Draw(SpriteRenderer &renderer, OrthographicCamera &camera);
   
    bool isInstanciated() const { return this->instanciated; }

private:
    bool instanciated;
};

#endif