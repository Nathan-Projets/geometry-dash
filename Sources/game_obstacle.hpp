#ifndef GAME_OBSTACLE_HPP
#define GAME_OBSTACLE_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "resource_manager.hpp"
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

    bool IsVisible() const { return this->Visible; }
    void setVisible(bool visible) { this->Visible = visible; }

    TileCode getType() const { return this->Type; }
    void setType(TileCode type)
    {
        this->Type = type;
        if (!(this->Type == TileCode::NOTHING))
        {
            this->Sprite = ResourceManager::GetTexture(TILESET.at(this->Type).TextureID);
        }
    }

    virtual void Draw(SpriteRenderer &renderer, OrthographicCamera &camera) override;

private:
    bool Solid, Dangerous;
    bool Visible;
    TileCode Type;
};

#endif