#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#include <math.h>
#endif

#ifndef PARTICLE_GENERATOR_HPP
#define PARTICLE_GENERATOR_HPP

#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "shader.hpp"
#include "texture.hpp"
#include "game_object.hpp"
#include "orthographic_camera.hpp"

enum Animation
{
    NO,
    TRAIL,
    DEATH
};

#ifndef PARTICLE
#define PARTICLE
struct Particle
{
    glm::vec2 Position, Velocity, Size;
    glm::vec4 Color;
    float Life;

    Particle() : Position(0.0f), Velocity(0.0f), Size(0.0f), Color(1.0f), Life(0.0f) {}
};
#endif

class ParticleGenerator
{
public:
    // constructor
    ParticleGenerator(Shader shader, Texture2D texture, unsigned int amount);
    ParticleGenerator(Shader shader, unsigned int amount);
    // update all particles
    void Update(float dt, GameObject &object, unsigned int newParticles, glm::vec2 offset = glm::vec2(0.0f, 0.0f));
    void ChangeState(Animation animation)
    {
        if (this->State != animation)
        {
            this->State = animation;
        }
    }
    // render all particles
    void Draw(OrthographicCamera &camera);
    void Reset();
    void Start() { this->Generate = true; }
    void Start(Animation state)
    {
        this->Generate = true;
        if (this->State != state)
        {
            this->State = state;
        }
    }
    void Stop()
    {
        this->Generate = false;
        this->Reset();
    }

private:
    // state
    std::vector<Particle> particles;
    unsigned int amount;
    Animation State{Animation::NO};
    // render state
    Shader shader;
    Texture2D texture;
    bool HasTexture, Generate;
    unsigned int VAO;
    // initializes buffer and vertex attributes
    void init();
    // returns the first Particle index that's currently unused e.g. Life <= 0.0f or 0 if no particle is currently inactive
    unsigned int firstUnusedParticle();
    // respawns particle
    void respawnParticle(Particle &particle, GameObject &object, glm::vec2 offset = glm::vec2(0.0f, 0.0f));
    void respawnParticleDeath(Particle &particle, GameObject &object);
};

#endif