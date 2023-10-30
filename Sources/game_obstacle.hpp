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

    bool IsInteracted() const { return this->Interacted; }
    void setInteracted(bool interacted) { this->Interacted = interacted; }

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
    void Reset();

private:
    bool Solid, Dangerous;
    // Variable to know if this obj has been "used"
    bool Interacted;
    bool Visible;
    TileCode Type;
};

#endif