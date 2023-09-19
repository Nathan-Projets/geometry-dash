#include "game.hpp"

UIRenderer *uiRenderer;
SpriteRenderer *Renderer;
TextRenderer *TxtRenderer;
ISoundEngine *SoundEngine = createIrrKlangDevice();

const glm::vec3 primaryBackgroundColor = glm::vec3(0.0f, 0.49f, 1.0f);

Game::Game(unsigned int width, unsigned int height) : WindowWidth(width), WindowHeight(height), State(GAME_MENU), Keys()
{
}

Game::~Game()
{
    delete Renderer;
    delete uiRenderer;
    delete TxtRenderer;
    SoundEngine->drop();
}

void Game::Init()
{
    ResourceManager::LoadShader("Resources/Shaders/sprite.vs", "Resources/Shaders/sprite.frag", nullptr, "sprite");

    // camera
    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(this->WindowWidth), static_cast<float>(this->WindowHeight), 0.0f, -1.0f, 1.0f);
    ResourceManager::GetShader("sprite").Use().SetInteger("image", 0);
    ResourceManager::GetShader("sprite").SetMatrix4("projection", projection);

    ResourceManager::LoadTexture("Resources/Textures/menu_bg_hd.png", true, "background");

    Renderer = new SpriteRenderer(ResourceManager::GetShader("sprite"));

    TxtRenderer = new TextRenderer(this->WindowWidth, this->WindowHeight);
    TxtRenderer->Load("Resources/Fonts/GeometryDash.ttf", 48);

    uiRenderer = new UIRenderer();

    // Interfaces in static, after a while it should load from a file (XML ? HTML ?)
    // And add Layout to the Canvas 

    const glm::vec3 titleColor = glm::vec3(1.0f, 0.725f, 0.0f);

    UIText *titleText = new UIText(std::string("GEOMETRY DASH"), 1.0f, TxtRenderer);
    glm::vec2 titleSize = TxtRenderer->computeSizeText(titleText->getContent(), titleText->getScale());
    titleText->setPosition(this->WindowWidth / 2 - titleSize.x / 2, 150.0f - titleSize.y / 2);
    titleText->setColor(titleColor);

    const glm::vec3 primaryColor = glm::vec3(1.0f);
    const glm::vec3 secondaryColor = glm::vec3(0.839f, 0.839f, 0.839f);

    UIText *playText = new UIText(std::string("PLAY!"), 0.8f, TxtRenderer);
    playText->setColor(primaryColor);
    UIText *customizeText = new UIText(std::string("Customize"), 0.6f, TxtRenderer);
    customizeText->setColor(secondaryColor);
    UIText *editorText = new UIText(std::string("Editor"), 0.6f, TxtRenderer);
    editorText->setColor(secondaryColor);

    UIButton *playButton = new UIButton(glm::vec2(50.0f, 50.0f), playText);
    playButton->setPosition(glm::vec2(this->WindowWidth / 2 - playButton->getSize().x / 2, this->WindowHeight / 2 - playButton->getSize().y / 2));
    playButton->setShader(ResourceManager::GetShader("sprite"));

    UIButton *playCustomize = new UIButton(glm::vec2(50.0f, 100.0f), customizeText);
    playCustomize->setPosition(glm::vec2(this->WindowWidth / 2 - playCustomize->getSize().x / 2, this->WindowHeight / 2 - playCustomize->getSize().y / 2 + playButton->getSize().y / 2 + 40.0f));
    playCustomize->setShader(ResourceManager::GetShader("sprite"));

    UIButton *playEditor = new UIButton(glm::vec2(50.0f, 150.0f), editorText);
    playEditor->setPosition(glm::vec2(this->WindowWidth / 2 - playEditor->getSize().x / 2, this->WindowHeight / 2 - playEditor->getSize().y / 2 + playButton->getSize().y / 2 + 40.0f + playCustomize->getSize().y / 2 + 40.0f));
    playEditor->setShader(ResourceManager::GetShader("sprite"));

    UICanvas *canvasMenu = new UICanvas("Menu");
    canvasMenu->AddElement(titleText);
    canvasMenu->AddElement(playButton);
    canvasMenu->AddElement(playCustomize);
    canvasMenu->AddElement(playEditor);

    uiRenderer->AddCanvas(canvasMenu);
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
        Renderer->DrawSprite(ResourceManager::GetTexture("background"), glm::vec2(0.0f, 0.0f), glm::vec2(this->WindowWidth, this->WindowHeight), 0.0f, primaryBackgroundColor);
        // TxtRenderer->RenderText("GEOMETRY DASH", this->WindowWidth / 2, 150.0f, 1.0f, glm::vec3(1.0f), Alignment::CENTER);
        uiRenderer->Render(std::string("Menu"));
    }
}
