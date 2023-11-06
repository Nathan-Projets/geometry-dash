#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#include <math.h>
#endif

#ifndef GAME_PLAYER_HPP
#define GAME_PLAYER_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "game_object.hpp"
#include "game_obstacle.hpp"
#include "texture.hpp"
#include "utilities.hpp"

class GamePlayer : public GameObject
{
public:
    GamePlayer();
    GamePlayer(glm::vec2 pos, glm::vec2 size, glm::vec2 velocity, Texture2D sprite);

    void Update(float dt);

    glm::vec2 Move(float dt);
    void Jump();
    void ApplyForce(glm::vec2 force);

    void Reset();
    void Reset(glm::vec2 position, glm::vec2 velocity);

    void Die()
    {
        this->Death = true;
        this->DeathTimer = 0.5f;
        this->DeathProcessed = false;
    }
    float getDeathTimer() const { return this->DeathTimer; }
    bool IsDead() const { return this->Death; }
    bool IsDeathProcessed() const { return this->DeathProcessed; }
    void setDeathProcessed(bool processed) { this->DeathProcessed = processed; }

    void setWin(bool win) { this->Win = win; }

    glm::vec2 getPosition() const { return this->Position; }

    glm::vec2 getInitialPosition() const { return this->InitialPosition; }
    glm::vec2 getInitialVelocity() const { return this->InitialVelocity; }

    float getJumpForce() const { return this->JumpForce; }
    void setJumpForce(float scalar) { this->JumpForce = scalar; }

    bool IsJumping() const { return this->Jumping; }
    void setIsJumping(bool isJumping) { this->Jumping = isJumping; }
    // Able or disable the ability to double jump
    void CanJump(bool canJump) { this->CanDoubleJump = canJump; }
    // Check if the player can double jump
    bool DoubleJump() const { return this->CanDoubleJump; }

    void setUnder(std::shared_ptr<GameObstacle> under) { this->Under = under; }
    std::shared_ptr<GameObstacle> getUnder() const { return this->Under; }

    virtual void Draw(SpriteRenderer &renderer, OrthographicCamera &camera) override;

private:
    glm::vec2 InitialPosition;
    glm::vec2 InitialVelocity;
    glm::vec2 Acceleration;
    float Mass;

    std::shared_ptr<GameObstacle> Under;

    float JumpForce;
    bool Jumping, CanDoubleJump;
    glm::vec2 Gravity;

    bool Death{false}, DeathProcessed{false}, Win{false};
    float DeathTimer{0.0f};

public:
    Texture2D Outline, SecondPart;
    glm::vec3 OutlineColor, SecondColor;
};

#endif