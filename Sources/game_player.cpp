#include "game_player.hpp"

GamePlayer::GamePlayer() : GameObject()
{
}

GamePlayer::GamePlayer(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite) : GameObject(pos, size, sprite, glm::vec3(1.0f), velocity)
{
    this->InitialPosition = pos;
    this->InitialVelocity = velocity;
    this->Gravity = glm::vec2(0.0f, 11.8f * SPRITE_HEIGHT);
    this->JumpForce = -20.0f * SPRITE_HEIGHT;
    this->Jumping = false;
    this->CanDoubleJump = false;
    this->Acceleration = glm::vec2(0.0f);
    this->Mass = 60;
    this->Under = nullptr;
    this->SecondColor = this->Color;
    this->OutlineColor = this->Color;
}

void GamePlayer::Update(float dt)
{
    if (!this->Death)
    {
        this->Move(dt);
    }
    else
    {
        if (this->DeathTimer > 0.0f)
        {
            this->DeathTimer -= dt;
        }
    }
}

float timestamp = 0.0f;
glm::vec2 GamePlayer::Move(float dt)
{
    if (this->Jumping)
    {
        this->ApplyForce(this->Gravity * this->Gravity);
    }
    else
    {
        this->CanJump(false);
    }

    if (this->Win)
    {
        timestamp += dt * 10.0f;

        this->Velocity += this->Acceleration * dt;
        this->Position.x += this->Velocity.x * dt;

        glm::vec2 dir(0.0f, SCREEN_HEIGHT / 2.0f - this->Position.y + 100.0f * std::cos(timestamp));
        this->Position.y += dir.y * dt;

        this->Rotation += glm::degrees(0.013f);
    }
    else
    {
        this->Velocity += this->Acceleration * dt;
        this->Position += this->Velocity * dt;
    }

    if (this->Jumping)
    {
        this->Rotation += glm::degrees(0.043f);
    }

    if (this->Under) // Almost grounded
    {
        if (this->Position.y + this->Size.y > this->Under->Position.y) // grounded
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

            int r = (int)this->Rotation % 90;
            if (r <= 45)
            {
                this->Rotation -= r;
            }
            else
            {
                this->Rotation += (90 - r);
            }
        }
    }

    this->Acceleration *= 0.0f;

    return this->Position;
}

void GamePlayer::Jump()
{
    this->Velocity.y *= 0.0f;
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
    this->Rotation = 0.0f;
    this->Death = false;
    this->DeathProcessed = false;
    this->Win = false;
    this->DeathTimer = 0.0f;
}

void GamePlayer::Reset(glm::vec2 position, glm::vec2 velocity)
{
    this->Position = position;
    this->Velocity = velocity;
    this->Rotation = 0.0f;
    this->Death = false;
    this->DeathProcessed = false;
    this->Win = false;
    this->DeathTimer = 0.0f;
}

void GamePlayer::Draw(SpriteRenderer &renderer, OrthographicCamera &camera)
{
    if (!this->Death)
    {
        renderer.DrawSprite(camera, this->Sprite, this->Position, this->Size, this->Rotation, this->Color);

        if (this->SecondPart.Width > 0) // Check existence
        {
            renderer.DrawSprite(camera, this->SecondPart, this->Position, this->Size, this->Rotation, this->SecondColor);
        }

        if (this->Outline.Width > 0) // Check existence
        {
            renderer.DrawSprite(camera, this->Outline, this->Position, this->Size, this->Rotation, this->OutlineColor);
        }
    }
}
