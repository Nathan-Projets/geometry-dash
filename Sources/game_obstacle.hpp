#ifndef GAME_OBSTACLE_HPP
#define GAME_OBSTACLE_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "game_object.hpp"
#include "texture.hpp"
#include "env.hpp"

class GameObstacle : public GameObject
{
public:
    GameObstacle();
    GameObstacle(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite);
    GameObstacle(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite, TileCode type);

    bool IsSolid() const { return this->Solid; }
    void setSolid(bool solid) { this->Solid = solid; }

    bool IsDangerous() const { return this->Dangerous; }
    void setDangerous(bool dangerous) { this->Dangerous = dangerous; }

    TileCode getType() const { return this->Type; }

private:
    bool Solid, Dangerous;
    TileCode Type;
};

#endif