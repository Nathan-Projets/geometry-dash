#include "game.hpp"

SpriteRenderer *Renderer;
TextRenderer *Text;
ISoundEngine *SoundEngine = createIrrKlangDevice();

Game::Game(unsigned int width, unsigned int height) : WindowWidth(width), WindowHeight(height), State(GAME_MENU), Keys()
{
}

Game::~Game()
{
    delete Renderer;
    delete Text;
    SoundEngine->drop();
}

void Game::Init()
{
    ResourceManager::LoadShader("Resources/Shaders/sprite.vs", "Resources/Shaders/sprite.frag", nullptr, "sprite");

    // camera
    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(this->WindowWidth), static_cast<float>(this->WindowHeight), 0.0f, -1.0f, 1.0f);
    ResourceManager::GetShader("sprite").Use().SetInteger("image", 0);
    ResourceManager::GetShader("sprite").SetMatrix4("projection", projection);

    Renderer = new SpriteRenderer(ResourceManager::GetShader("sprite"));

    Text = new TextRenderer(this->WindowWidth, this->WindowHeight);
    Text->Load("Resources/Fonts/GeometryDash.ttf", 24);
}

void Game::ProcessInput(float dt)
{
}

void Game::Update(float dt)
{
}

void Game::Render()
{
    if (this->State == GAME_MENU)
    {
        Text->RenderText("GEOMETRY DASH", this->WindowWidth / 2, this->WindowHeight / 2, 1.0f, glm::vec3(1.0f), Alignment::CENTER);
    }
}
