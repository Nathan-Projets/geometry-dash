#include "game.hpp"

UIRenderer *uiRenderer;
SpriteRenderer *Renderer;
TextRenderer *TxtRenderer;
ISoundEngine *SoundEngine = createIrrKlangDevice();

OrthographicCamera *Camera;
GamePlayer *Player;

/**
 * Global constant
 */

const glm::vec3 primaryBackgroundColor = glm::vec3(0.0f, 0.49f, 1.0f);
const glm::vec3 primaryGroundColor = glm::vec3(0.0f, 0.0f, 1.0f);
const glm::vec3 titleColor = glm::vec3(1.0f, 0.725f, 0.0f);
const glm::vec3 primaryColor = glm::vec3(1.0f);
const glm::vec3 secondaryColor = glm::vec3(0.839f, 0.839f, 0.839f);

Game::Game(unsigned int width, unsigned int height) : WindowWidth(width), WindowHeight(height), State(GAME_MENU), Keys()
{
}

Game::~Game()
{
    delete Camera;
    delete Player;
    delete Renderer;
    delete uiRenderer;
    delete TxtRenderer;
    SoundEngine->drop();
}

void Game::Init()
{
    /**************************
     ********* Camera *********
     **************************/

    OrthographicCamera::Frustrum frustrum = {0.0f, static_cast<float>(this->WindowWidth), static_cast<float>(this->WindowHeight), 0.0f, -1.0f, 1.0f};
    Camera = new OrthographicCamera(frustrum);

    /**************************
     ******** Textures ********
     **************************/

    ResourceManager::LoadShader("Resources/Shaders/sprite.vs", "Resources/Shaders/sprite.frag", nullptr, "sprite");

    ResourceManager::GetShader("sprite").Use().SetInteger("image", 0);
    ResourceManager::GetShader("sprite").SetMatrix4("projection", Camera->GetViewProjectionMatrix());

    ResourceManager::LoadTexture("Resources/Textures/menu_bg_hd.png", true, "background");
    ResourceManager::LoadTexture("Resources/Textures/ground.png", true, "ground");

    ResourceManager::LoadTexture("Resources/Textures/Sprite-spike-top.png", true, "spike");

    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube-first-part.png", true, "cube1");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube-second-part.png", true, "cube1.2");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube-outline.png", true, "cube1.3");

    /**************************
     ******** Renderers *******
     **************************/

    Renderer = new SpriteRenderer(ResourceManager::GetShader("sprite"));

    TxtRenderer = new TextRenderer(this->WindowWidth, this->WindowHeight);
    TxtRenderer->Load("Resources/Fonts/GeometryDash.ttf", 48);

    uiRenderer = new UIRenderer();

    /**************************
     ********* UI MENU ********
     **************************/

    UIText *titleText = new UIText(std::string("GEOMETRY DASH"), 1.0f, TxtRenderer);
    glm::vec2 titleSize = TxtRenderer->computeSizeText(titleText->getContent(), titleText->getScale());
    titleText->setPosition(this->WindowWidth / 2 - titleSize.x / 2, 150.0f - titleSize.y / 2);
    titleText->setColor(titleColor);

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

    /**************************
     ********* Levels *********
     **************************/

    GameLevel one;
    one.Load("Resources/Levels/one.xml", this->WindowWidth, this->WindowHeight);

    this->Levels.push_back(one);
    this->Level = 0;

    /**************************
     ********* Player *********
     **************************/

    float unit_width = SCREEN_WIDTH / SPRITE_PER_WIDTH;
    float unit_height = SCREEN_HEIGHT / SPRITE_PER_HEIGHT;

    glm::vec2 size(unit_width, unit_height);
    glm::vec2 pos(unit_width, unit_height * (SPRITE_PER_HEIGHT - 1) - size.y);
    Player = new GamePlayer(pos, size, glm::vec2(unit_width * 6, 0.0f), ResourceManager::GetTexture("cube1"));
}

void Game::ProcessInput(float dt)
{
    if (this->State == GAME_MENU)
    {
        if (this->Keys[GLFW_KEY_P] && !this->KeysProcessed[GLFW_KEY_P])
        {
            this->State = GAME_ACTIVE;
            this->KeysProcessed[GLFW_KEY_P] = true;
        }
    }
    else if (this->State == GAME_ACTIVE)
    {
        if (this->Keys[GLFW_KEY_Q] && !this->KeysProcessed[GLFW_KEY_Q])
        {
            this->State = GAME_MENU;
            this->KeysProcessed[GLFW_KEY_Q] = true;
        }

        if (this->Keys[GLFW_KEY_SPACE] && !this->KeysProcessed[GLFW_KEY_SPACE])
        {
            if (!Player->IsJumping())
            {
                Player->Jump();
                // Player->AddForce(glm::vec2(0.0f, 250.0f * -250.0f * 50.0f));
            }
            this->KeysProcessed[GLFW_KEY_SPACE] = true;
        }

        if (this->Keys[GLFW_KEY_E] && !this->KeysProcessed[GLFW_KEY_E])
        {

            Player->Position.y = 0;

            this->KeysProcessed[GLFW_KEY_E] = true;
        }
    }
}

void Game::Update(float dt)
{
    if (this->State == GAME_ACTIVE)
    {
        glm::vec2 lastPosition = Player->getPosition();
        glm::vec2 newPosition = Player->Move(dt);

        glm::vec2 deltaPosition = newPosition - lastPosition;

        glm::vec3 newPositionCamera = glm::vec3(Camera->GetPosition().x + deltaPosition.x, Camera->GetPosition().y, Camera->GetPosition().z);
        Camera->SetPosition(newPositionCamera);
    }
    else if (this->State == GAME_MENU)
    {
        if (Player->Position != Player->getInitialVelocity())
        {
            Camera->ResetPosition();
            Player->Reset();
        }
    }
}

void Game::Render()
{
    if (this->State == GAME_MENU)
    {
        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("background"), glm::vec2(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f), glm::vec2(this->WindowWidth, this->WindowWidth), 0.0f, primaryBackgroundColor);
        uiRenderer->Render(std::string("Menu"));
    }
    else if (this->State == GAME_ACTIVE)
    {
        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("background"), glm::vec2(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f), glm::vec2(this->WindowWidth, this->WindowWidth), 0.0f, primaryBackgroundColor);
        int numberOfSprite = int(std::ceil(SPRITE_PER_WIDTH / 3.0f));
        for (int i = 0; i < numberOfSprite; i++)
        {
            glm::vec2 size(3 * (SCREEN_WIDTH / SPRITE_PER_WIDTH), 3 * (SCREEN_HEIGHT / SPRITE_PER_HEIGHT));
            float x = i * size.x;
            float unit_height = SCREEN_HEIGHT / SPRITE_PER_HEIGHT;
            float y = unit_height * (SPRITE_PER_HEIGHT - 1);
            Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("ground"), glm::vec2(x, y), glm::vec2(size.x, size.y), 0.0f, primaryGroundColor);
        }
        this->Levels[this->Level].Draw(*Renderer, *Camera);
        Player->Draw(*Renderer, *Camera);
    }
}
