#include "game_obstacle.hpp"

GameObstacle::GameObstacle() : GameObject()
{
}

GameObstacle::GameObstacle(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite) : GameObject(pos, size, sprite, glm::vec3(1.0f), velocity)
{
    this->Solid = false;
    this->Type = TileCode::FLOOR;
    this->Dangerous = false;
    this->Visible = true;
    this->Interacted = false;
}

GameObstacle::GameObstacle(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite, TileCode type) : GameObject(pos, size, sprite, glm::vec3(1.0f), velocity)
{
    this->Solid = false;
    this->Type = type;
    this->Dangerous = false;
    this->Visible = true;
    this->Interacted = false;
}

void GameObstacle::Draw(SpriteRenderer &renderer, OrthographicCamera &camera)
{
    if (!(this->Type == TileCode::NOTHING) && this->Visible)
    {
        renderer.DrawSprite(camera, this->Sprite, this->Position, this->Size, this->Rotation, this->Color);
    }
}

void GameObstacle::Reset()
{
    this->Interacted = false;
}
