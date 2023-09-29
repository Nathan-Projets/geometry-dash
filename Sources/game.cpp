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
const glm::vec3 hoverColor = glm::vec3(1.0f, 0.922f, 0.631f);

const glm::vec3 blueColor = glm::vec3(0.0f, 0.784f, 1.0f);
const glm::vec3 orangeColor = glm::vec3(1.0f, 0.725f, 0.0f);

const glm::vec3 cameraInitialPosition = glm::vec3(0.0f, 2.0f * SPRITE_HEIGHT, 0.0f);

Game::Game(unsigned int width, unsigned int height) : WindowWidth(width), WindowHeight(height), State(GAME_MENU), FramesPerSecond(std::string("")), Keys(), Mouse(glm::vec2(0.0f)), MouseClick(glm::bvec2(false)), MouseClickProcessed(glm::bvec2(false)), MouseHover(false)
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
    Camera->SetPosition(cameraInitialPosition);

    /**************************
     ******** Textures ********
     **************************/

    ResourceManager::LoadShader("Resources/Shaders/sprite.vs", "Resources/Shaders/sprite.frag", nullptr, "sprite");

    ResourceManager::GetShader("sprite").Use().SetInteger("image", 0);
    ResourceManager::GetShader("sprite").SetMatrix4("projection", Camera->GetViewProjectionMatrix());

    ResourceManager::LoadTexture("Resources/Textures/menu_bg_hd.png", true, "background");
    ResourceManager::LoadTexture("Resources/Textures/ground.png", true, "ground");

    ResourceManager::LoadTexture("Resources/Textures/Sprite-spike-top.png", true, "spike");

    ResourceManager::LoadTexture("Resources/Textures/Sprite_Win.png", true, "winarea");

    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube1-first-part.png", true, "cube1");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube1-second-part.png", true, "cube1.2");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube1-outline.png", true, "cube1.3");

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
    playButton->AddHandlerClick(
        [this]()
        {
            this->State = GameState::GAME_MENU_LEVEL;
        });

    UIButton *playCustomize = new UIButton(glm::vec2(50.0f, 100.0f), customizeText);
    playCustomize->setPosition(glm::vec2(this->WindowWidth / 2 - playCustomize->getSize().x / 2, this->WindowHeight / 2 - playCustomize->getSize().y / 2 + playButton->getSize().y / 2 + 40.0f));
    playCustomize->setShader(ResourceManager::GetShader("sprite"));
    playCustomize->AddHandlerClick(
        [this]()
        {
            this->State = GameState::GAME_MENU_CUBE;
        });

    UIButton *playEditor = new UIButton(glm::vec2(50.0f, 150.0f), editorText);
    playEditor->setPosition(glm::vec2(this->WindowWidth / 2 - playEditor->getSize().x / 2, this->WindowHeight / 2 - playEditor->getSize().y / 2 + playButton->getSize().y / 2 + 40.0f + playCustomize->getSize().y / 2 + 40.0f));
    playEditor->setShader(ResourceManager::GetShader("sprite"));
    playEditor->AddHandlerClick(
        [this]()
        {
            this->State = GameState::GAME_MENU_EDITOR;
        });

    UICanvas *canvasMenu = new UICanvas("Menu");
    canvasMenu->AddElement(titleText);
    canvasMenu->AddElement(playButton);
    canvasMenu->AddElement(playCustomize);
    canvasMenu->AddElement(playEditor);

    uiRenderer->AddCanvas(canvasMenu);

    /**************************
     ********* UI WON *********
     **************************/

    UIText *winText = new UIText(std::string("Level completed!"), 0.8f, TxtRenderer);
    glm::vec2 winTextSize = TxtRenderer->computeSizeText(winText->getContent(), winText->getScale());
    winText->setPosition(this->WindowWidth / 2 - winTextSize.x / 2, this->WindowHeight / 2 - winTextSize.y / 2);
    winText->setColor(primaryColor);

    UIText *winSubText = new UIText(std::string("Use [ENTER] to go back to menu."), 0.5f, TxtRenderer);
    glm::vec2 winSubTextSize = TxtRenderer->computeSizeText(winSubText->getContent(), winSubText->getScale());
    winSubText->setPosition(this->WindowWidth / 2 - winSubTextSize.x / 2, this->WindowHeight / 2 - winSubTextSize.y / 2 + winTextSize.y + 20.0f);
    winSubText->setColor(secondaryColor);

    UICanvas *canvasWinInterface = new UICanvas("WinInterface");
    canvasWinInterface->AddElement(winText);
    canvasWinInterface->AddElement(winSubText);

    uiRenderer->AddCanvas(canvasWinInterface);

    /**************************
     ******** UI DEBUG ********
     **************************/

    std::cout << this->FramesPerSecond << std::endl;

    UIText *fpsText = new UIText(this->FramesPerSecond.data(), 0.4f, TxtRenderer);
    fpsText->setColor(primaryColor);
    fpsText->setPosition(glm::vec2(10.0f));

    UIText *mousePosText = new UIText(std::string(std::to_string(this->Mouse.x) + ", " + std::to_string(this->Mouse.y)), 0.4f, TxtRenderer);
    mousePosText->setColor(primaryColor);
    mousePosText->setPosition(fpsText->getPosition() + glm::vec2(0.0f, 20.0f));

    UICanvas *canvasDebugInterface = new UICanvas("Debug");
    canvasDebugInterface->AddElement(fpsText);
    canvasDebugInterface->AddElement(mousePosText);

    uiRenderer->AddCanvas(canvasDebugInterface);

    /**************************
     ********* Levels *********
     **************************/

    for (const auto &entry : std::filesystem::directory_iterator("Resources/Levels/"))
    {
        GameLevel level;
        level.Load(entry.path().string().data(), this->WindowWidth, this->WindowHeight);
        this->Levels.push_back(level);
    }

    this->Level = 0;

    /**************************
     ********* Player *********
     **************************/

    glm::vec2 size(SPRITE_WIDTH, SPRITE_HEIGHT);
    glm::vec2 pos(SPRITE_WIDTH * 1, SPRITE_HEIGHT * (SPRITE_PER_HEIGHT - 1));
    Player = new GamePlayer(pos, size, glm::vec2(SPRITE_WIDTH * 7, 0.0f), ResourceManager::GetTexture("cube1"));
    Player->Color = orangeColor;
    Player->SecondPart = ResourceManager::GetTexture("cube1.2");
    Player->SecondColor = blueColor;
    Player->Outline = ResourceManager::GetTexture("cube1.3");
    Player->OutlineColor = glm::vec3(0.0f);

    /**************************
     ******** UI LEVELS *******
     **************************/

    std::vector<UIText> uiLevels;

    UICanvas *canvasLevelsInterface = new UICanvas("Levels");

    UIElement *previous = nullptr;

    for (int i = 0; i < this->Levels.size(); i++)
    {
        UIText *txt = new UIText("Level " + std::to_string(i + 1), 0.4f, TxtRenderer);
        UIButton *lvlButton = new UIButton(glm::vec2(50.0f, 50.0f), txt);
        lvlButton->setColor(primaryColor);
        lvlButton->setShader(ResourceManager::GetShader("sprite"));
        lvlButton->AddHandlerClick(
            [this, i]()
            {
                this->Level = i;
                this->State = GameState::GAME_ACTIVE;
            });

        if (previous)
        {
            lvlButton->setPosition(previous->getPosition() + glm::vec2(0.0f, 25.0f));
        }
        else
        {
            lvlButton->setPosition(glm::vec2(0.0f, 0.0f));
        }

        previous = lvlButton;

        canvasLevelsInterface->AddElement(lvlButton);
    }

    uiRenderer->AddCanvas(canvasLevelsInterface);
}

void Game::ProcessInput(float dt)
{
    if (this->State == GAME_MENU)
    {
        if (this->Keys[GLFW_KEY_P] && !this->KeysProcessed[GLFW_KEY_P])
        {
            this->State = GAME_ACTIVE;
            this->Levels[this->Level].Win = false;
            this->KeysProcessed[GLFW_KEY_P] = true;
        }

        bool atLeastOne = false;

        // check if we hover over a button and if a previous button is no longer hovered over
        auto canvases = uiRenderer->GetCanvases();
        for (auto &canvas : canvases)
        {
            auto elements = canvas.second->GetElements();

            for (auto &element : elements)
            {
                UIButton *elementButton = dynamic_cast<UIButton *>(element);
                if (elementButton)
                {
                    if (CheckCollision(this->Mouse, element->getPosition(), element->getSize()))
                    {
                        elementButton->getText()->setColor(hoverColor);
                        atLeastOne = true;
                        if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                        {
                            elementButton->HandleClick();
                            atLeastOne = false;
                            this->MouseClickProcessed[0] = true;
                            break;
                        }
                    }
                    else
                    {
                        if (elementButton->getText()->getInitialColor() != elementButton->getText()->getColor())
                        {
                            elementButton->getText()->setColor(elementButton->getText()->getInitialColor());
                        }
                    }
                }
            }
        }

        if (atLeastOne)
        {
            this->MouseHover = true;
        }
        else
        {
            this->MouseHover = false;
        }
    }
    else if (this->State == GAME_MENU_LEVEL)
    {
        bool atLeastOne = false;

        // check if we hover over a button and if a previous button is no longer hovered over
        auto canvases = uiRenderer->GetCanvases();
        for (auto &canvas : canvases)
        {
            auto elements = canvas.second->GetElements();

            for (auto &element : elements)
            {
                UIButton *elementButton = dynamic_cast<UIButton *>(element);
                if (elementButton)
                {
                    if (CheckCollision(this->Mouse, element->getPosition(), element->getSize()))
                    {
                        elementButton->getText()->setColor(hoverColor);
                        atLeastOne = true;
                        if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                        {
                            elementButton->HandleClick();
                            atLeastOne = false;
                            this->MouseClickProcessed[0] = true;
                            break;
                        }
                    }
                    else
                    {
                        if (elementButton->getText()->getInitialColor() != elementButton->getText()->getColor())
                        {
                            elementButton->getText()->setColor(elementButton->getText()->getInitialColor());
                        }
                    }
                }
            }
        }

        if (atLeastOne)
        {
            this->MouseHover = true;
        }
        else
        {
            this->MouseHover = false;
        }
    }
    else if (this->State == GAME_ACTIVE)
    {
        if (this->Keys[GLFW_KEY_S] && !this->KeysProcessed[GLFW_KEY_S])
        {
            this->Levels[this->Level].Save(this->WindowWidth, this->WindowHeight);
            this->KeysProcessed[GLFW_KEY_S] = true;
        }

        if (this->MouseClick[0] && !this->MouseClickProcessed[0])
        {
            int mouseX = static_cast<int>((this->Mouse[0] + Camera->GetPosition().x) / SPRITE_WIDTH);
            int mouseY = static_cast<int>((this->Mouse[1] + Camera->GetPosition().y) / SPRITE_HEIGHT);

            auto it = this->Levels[this->Level].Tiles.find(std::make_pair(mouseX, mouseY));
            if (it != this->Levels[this->Level].Tiles.end())
            {
                auto obj = it->second;
                obj->setType(TileCode::FLOOR);
            }
            else
            {
                glm::vec2 pos(mouseX * SPRITE_WIDTH, mouseY * SPRITE_HEIGHT);
                glm::vec2 size(SPRITE_WIDTH, SPRITE_HEIGHT);
                glm::vec3 color(0.49f, 0.49f, 1.0f);

                std::shared_ptr<GameObstacle> gameObj = std::make_shared<GameObstacle>(pos, size, glm::vec2(0.0f), ResourceManager::GetTexture(TILESET.at(TileCode::FLOOR).TextureID), TileCode::FLOOR);
                gameObj->Color = color;
                gameObj->setSolid(true);

                this->Levels[this->Level].Tiles[std::make_pair(mouseX, mouseY)] = gameObj;
            }

            this->MouseClickProcessed[0] = true;
        }

        if (this->MouseClick[1] && !this->MouseClickProcessed[1])
        {
            int mouseX = static_cast<int>((this->Mouse[0] + Camera->GetPosition().x) / SPRITE_WIDTH);
            int mouseY = static_cast<int>((this->Mouse[1] + Camera->GetPosition().y) / SPRITE_HEIGHT);

            auto it = this->Levels[this->Level].Tiles.find(std::make_pair(mouseX, mouseY));
            if (it != this->Levels[this->Level].Tiles.end())
            {
                this->Levels[this->Level].Tiles.erase(it);
            }

            this->MouseClickProcessed[1] = true;
        }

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
            }
            this->KeysProcessed[GLFW_KEY_SPACE] = true;
        }
    }
    else if (this->State == GAME_WON)
    {
        if (this->Keys[GLFW_KEY_ENTER] && !this->KeysProcessed[GLFW_KEY_ENTER])
        {
            this->State = GAME_MENU;
            this->KeysProcessed[GLFW_KEY_ENTER] = true;
        }
    }
}

void Game::Update(float dt)
{
    this->FramesPerSecond = "FPS: " + std::to_string(int(std::ceil(1.0f / dt)));
    ((UIText *)uiRenderer->GetCanvas("Debug")->GetElement(0))->setContent(this->FramesPerSecond);                                                             // FPS Text
    ((UIText *)uiRenderer->GetCanvas("Debug")->GetElement(1))->setContent(std::string(std::to_string(this->Mouse.x) + ", " + std::to_string(this->Mouse.y))); // Mouse Position Text

    if (this->State == GAME_ACTIVE)
    {
        glm::vec2 lastPosition = Player->getPosition();
        glm::vec2 newPosition = Player->Move(dt);
        glm::vec2 deltaPosition = newPosition - lastPosition;

        glm::vec3 newPositionCamera = glm::vec3(Camera->GetPosition().x + deltaPosition.x, Camera->GetPosition().y, Camera->GetPosition().z);

        float sizeLevel = (this->Levels[this->Level].Max.x + 1) * (SCREEN_WIDTH / SPRITE_PER_WIDTH);

        if (newPositionCamera.x + this->WindowWidth <= sizeLevel)
        {
            Camera->SetPosition(newPositionCamera);
        }

        // Check collision player's neighbours

        int playerCenterX = static_cast<int>((Player->getPosition().x + (Player->Size.x / 2.0f)) / SPRITE_WIDTH);
        int playerCenterY = static_cast<int>((Player->getPosition().y + (Player->Size.y / 2.0f)) / SPRITE_HEIGHT);

        std::shared_ptr<GameObstacle> somethingUnder = nullptr;

        // TODO: Remove bottom left and bottom right to resolve occasional collision detection which restart player
        for (int i = -1; i <= 1; i++)
        {
            int objX = playerCenterX + i;
            for (int j = -1; j <= 1; j++)
            {
                int objY = playerCenterY + j;
                auto it = this->Levels[this->Level].Tiles.find(std::make_pair(objX, objY));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;

                    float aMinX = Player->Position.x;
                    float aMaxX = Player->Position.x + Player->Size.x;
                    float aMinY = Player->Position.y;
                    float aMaxY = Player->Position.y + Player->Size.y;

                    float bMinX = obj->Position.x;
                    float bMaxX = obj->Position.x + obj->Size.x;
                    float bMinY = obj->Position.y;
                    float bMaxY = obj->Position.y + obj->Size.y;

                    bool collisionX = aMinX <= bMaxX && aMaxX >= bMinX;
                    bool collisionY = aMinY <= bMaxY && aMaxY >= bMinY;

                    if (collisionX && collisionY)
                    {
                        if (obj->getType() == TileCode::WINAREA)
                        {
                            this->Levels[this->Level].Win = true;
                            break;
                        }

                        glm::vec2 centerObj(obj->Position + (obj->Size / 2.0f));
                        if (obj->Size.x > SPRITE_WIDTH) // If this is the ground
                        {
                            centerObj = glm::vec2(obj->Position + (obj->Size / (2.0f * 3.0f)));
                        }
                        glm::vec2 centerPlayer(Player->Position + (Player->Size / 2.0f));
                        glm::vec2 difference = centerPlayer - centerObj;

                        Direction dir(VectorDirection(difference));

                        switch (dir)
                        {
                        case LEFT:
                            if (obj->IsSolid() || obj->IsDangerous())
                            {
                                Player->Reset();
                                Camera->SetPosition(cameraInitialPosition);
                            }
                            break;
                        case RIGHT:
                            break;
                        case UP:
                            if (obj->IsSolid())
                            {
                                somethingUnder = obj;
                            }
                            if (obj->IsDangerous())
                            {
                                Player->Reset();
                                Camera->SetPosition(cameraInitialPosition);
                            }
                            break;
                        case DOWN:
                            if (obj->IsSolid())
                            {
                                Player->Position.y += Player->Size.y - std::abs(difference.y);
                                Player->Velocity.y *= 0.0f;
                            }
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }

        if (!this->Levels[this->Level].IsCompleted())
        {
            Player->setUnder(somethingUnder);

            if (!Player->getUnder())
            {
                Player->setIsJumping(true);
            }
        }
        else
        {
            this->State = GAME_WON;
        }
    }
    else if (this->State == GAME_MENU)
    {
        if (Player->Position != Player->getInitialVelocity())
        {
            Camera->SetPosition(cameraInitialPosition);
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
    else if (this->State == GAME_MENU_LEVEL)
    {
        uiRenderer->Render(std::string("Levels"));
    }
    else if (this->State == GAME_ACTIVE || this->State == GAME_WON)
    {
        glm::vec2 sizeB(this->WindowWidth, this->WindowWidth);
        glm::vec2 posB(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f);

        float sizeLevel = (this->Levels[this->Level].Max.x + 1) * (SCREEN_WIDTH / SPRITE_PER_WIDTH);
        int numberBG = ceil(sizeLevel / sizeB.x);

        for (int i = -1; i < numberBG; i++)
        {
            Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("background"), glm::vec2(i * sizeB.x, posB.y), sizeB, 0.0f, primaryBackgroundColor);
        }

        this->Levels[this->Level].Draw(*Renderer, *Camera);
        Player->Draw(*Renderer, *Camera);
        uiRenderer->Render(std::string("Debug"));
    }

    if (this->State == GAME_WON)
    {
        uiRenderer->Render(std::string("WinInterface"));
    }
}

Direction Game::VectorDirection(glm::vec2 target)
{
    glm::vec2 compass[] = {
        glm::vec2(0.0f, -1.0f), // up
        glm::vec2(1.0f, 0.0f),  // right
        glm::vec2(0.0f, 1.0f),  // down
        glm::vec2(-1.0f, 0.0f)  // left
    };

    float max = 0.0f;
    unsigned int best_match = -1;

    for (unsigned int i = 0; i < 4; i++)
    {
        float dot_product = glm::dot(glm::normalize(target), compass[i]);
        if (dot_product > max)
        {
            max = dot_product;
            best_match = i;
        }
    }

    return (Direction)best_match;
}

bool Game::CheckCollision(glm::vec2 point, glm::vec2 posBox, glm::vec2 sizeBox)
{
    bool intersectX = point.x >= posBox.x && point.x <= (posBox.x + sizeBox.x);
    bool intersectY = point.y >= posBox.y && point.y <= (posBox.y + sizeBox.y);

    return (intersectX && intersectY);
}