#include "game_player.hpp"

GamePlayer::GamePlayer() : GameObject()
{
}

GamePlayer::GamePlayer(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite) : GameObject(pos, size, sprite, glm::vec3(1.0f), velocity)
{
    this->InitialPosition = pos;
    this->InitialVelocity = velocity;
    this->Gravity = glm::vec2(0.0f, 6 * 50.0f);
    this->JumpForce = -9.5 * 50.0f;
    this->Jumping = false;
    this->Acceleration = glm::vec2(0.0f);
    this->Mass = 60;
    this->Under = nullptr;
}

glm::vec2 GamePlayer::Move(float dt)
{
    if (this->Jumping)
    {
        this->ApplyForce(this->Gravity * this->Gravity);
    }

    this->Velocity += this->Acceleration * dt;
    this->Position += this->Velocity * dt;

    if (this->Jumping)
    {
        this->Rotation += glm::degrees(0.033f);
    }

    if (this->Under) // Almost grounded
    {
        this->Rotation = lerp(this->Rotation, 0.0f, 0.5f);
        if (this->Position.y + this->Size.y > this->Under->Position.y)  // grounded
        {
            glm::vec2 centerObj(this->Under->Position + (this->Under->Size / 2.0f));
            if (this->Under->Size.x > SPRITE_WIDTH) // If this is the ground
            {
                centerObj = glm::vec2(this->Under->Position + (this->Under->Size / (2.0f * 3.0f)));
            }

            glm::vec2 centerPlayer(this->Position + (this->Size / 2.0f));
            glm::vec2 difference = centerPlayer - centerObj;

            this->Position.y -= this->Size.y - std::abs(difference.y);
            this->Jumping = false;
            this->Velocity.y *= 0.0f;
            this->Rotation = 0.0f;
        }
    }

    this->Acceleration *= 0.0f;

    return this->Position;
}

void GamePlayer::Jump()
{
    this->Velocity.y += this->JumpForce;
    this->Jumping = true;
    this->Under = nullptr;
}

void GamePlayer::ApplyForce(glm::vec2 force)
{
    this->Acceleration += glm::vec2(force.x / this->Mass, force.y / this->Mass);
}

void GamePlayer::Reset()
{
    this->Position = this->InitialPosition;
    this->Velocity = this->InitialVelocity;
}

void GamePlayer::Reset(glm::vec2 position, glm::vec2 velocity)
{
    this->Position = position;
    this->Velocity = velocity;
}