#include "particle_generator.hpp"

ParticleGenerator::ParticleGenerator(Shader shader, Texture2D texture, unsigned int amount) : shader(shader), texture(texture), amount(amount)
{
    this->HasTexture = true;
    this->Generate = true;
    this->init();
}

ParticleGenerator::ParticleGenerator(Shader shader, unsigned int amount) : shader(shader), amount(amount)
{
    this->HasTexture = false;
    this->Generate = true;
    this->init();
}

void ParticleGenerator::Update(float dt, GameObject &object, unsigned int newParticles, glm::vec2 offset)
{
    if (this->Generate)
    {
        if (this->State == Animation::DEATH)
        {
            for (unsigned int i = 0; i < this->amount; ++i)
            {
                int unusedParticle = i;
                if (i < 50)
                {
                    this->respawnParticleDeath(this->particles[unusedParticle], object);
                }
                else
                {
                    this->particles[unusedParticle].Life = 0.0f;
                }
            }

            this->State = Animation::NO;
        }
        else if (this->State == Animation::TRAIL)
        {
            for (unsigned int i = 0; i < newParticles; ++i)
            {
                int unusedParticle = this->firstUnusedParticle();
                this->respawnParticle(this->particles[unusedParticle], object, offset);
            }
        }
    }
    // update all particles
    for (unsigned int i = 0; i < this->amount; ++i)
    {
        Particle &p = this->particles[i];
        p.Life -= dt; // reduce life
        if (p.Life > 0.0f)
        { // particle is alive, thus update
            p.Position -= p.Velocity * dt;
            p.Size -= 2.5f * dt;
            p.Color.a -= dt * 2.5f;
            if (p.Size.x < 0.0f)
                p.Life = 0.0f;
        }
    }
}

// render all particles
void ParticleGenerator::Draw(OrthographicCamera &camera)
{
    glBlendFunc(GL_SRC_ALPHA, GL_ONE); // glow
    this->shader.Use();
    for (Particle particle : this->particles)
    {
        if (particle.Life > 0.0f)
        {
            this->shader.SetMatrix4("projection", camera.GetViewProjectionMatrix());
            this->shader.SetBool("HasTexture", this->HasTexture);
            this->shader.SetVector2f("offset", particle.Position);
            this->shader.SetVector4f("color", particle.Color);
            this->shader.SetVector2f("size", particle.Size);
            if (this->HasTexture)
                this->texture.Bind();
            glBindVertexArray(this->VAO);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            glBindVertexArray(0);
        }
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void ParticleGenerator::Reset()
{
    for (Particle particle : this->particles)
    {
        particle.Life = 0.0f;
    }

    this->State = Animation::NO;
}

void ParticleGenerator::init()
{
    // set up mesh and attribute properties
    unsigned int VBO;
    float particle_quad[] = {
        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f,

        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f};
    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(this->VAO);
    // fill mesh buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(particle_quad), particle_quad, GL_STATIC_DRAW);
    // set mesh attributes
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glBindVertexArray(0);

    this->shader.Use().SetBool("HasTexture", this->HasTexture);

    // create this->amount default particle instances
    for (unsigned int i = 0; i < this->amount; ++i)
        this->particles.push_back(Particle());
}

unsigned int lastUsedParticle = 0;
unsigned int ParticleGenerator::firstUnusedParticle()
{
    // first search from last used particle, this will usually return almost instantly
    for (unsigned int i = lastUsedParticle; i < this->amount; ++i)
    {
        if (this->particles[i].Life <= 0.0f)
        {
            lastUsedParticle = i;
            return i;
        }
    }
    // otherwise, do a linear search
    for (unsigned int i = 0; i < lastUsedParticle; ++i)
    {
        if (this->particles[i].Life <= 0.0f)
        {
            lastUsedParticle = i;
            return i;
        }
    }

    lastUsedParticle = 0;
    return 0;
}

void ParticleGenerator::respawnParticle(Particle &particle, GameObject &object, glm::vec2 offset)
{
    float random = ((rand() % 100) - 50) / 20.0f;     // between -5 and 5
    float rColor = 0.19f + ((rand() % 100) / 255.0f); // 150 - 50
    particle.Position = object.Position + random + offset;
    particle.Position.x = object.Position.x;
    random = (rand() % 100) / 100.0f; // between 0 and 1
    particle.Size = glm::vec2(object.Size / 5.0f * random);
    particle.Color = glm::vec4(0.2f, rColor, 0.92f, 1.0f);
    particle.Life = 1.5f;
    particle.Velocity = object.Velocity * 0.1f;
}

void ParticleGenerator::respawnParticleDeath(Particle &particle, GameObject &object)
{
    float random = ((rand() % 100) - 50) / 20.0f;     // between -5 and 5
    float rColor = 0.19f + ((rand() % 100) / 255.0f); // 150 - 50
    particle.Position = object.Position + object.Size / 2.0f;
    random = (rand() % 100) / 100.0f; // between 0 and 1
    particle.Size = glm::vec2(object.Size / 3.0f * random);
    particle.Color = glm::vec4(0.2f, rColor, 0.92f, 1.0f);
    particle.Life = 0.50f;

    glm::vec2 dir(0.0f, 0.0f);
    glm::vec2 radius(object.Size / 2.0f);
    random = (rand() % 100) * 3.6f; // between 0 and 360
    dir.x = radius.x * std::sin(M_PI * 2 * random / 360);
    dir.y = radius.y * std::cos(M_PI * 2 * random / 360);
    particle.Velocity = dir + dir * (25.0f * (rand() % 100) / 100.0f);
}
