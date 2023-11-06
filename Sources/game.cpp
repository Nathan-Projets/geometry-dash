#include "game.hpp"

/**
 * I would like to erase everything and do it all again because of the spaghetti code but I think I will move on to another game.
 * It was really fun to do, because I could focus solely on how to do things my way (it is an existing game so everything is already designed and implemented).
 * Apart from the resources took from the actual game, I didn't use any guide, so I truly feel like I improved! I want to implement lots of new things with different
 * algorithms like SAT collision which I think would be nice for the triangle collision but I'll let this game in this state and try to apply everything to a new game.
 * Excuse me if you find better way to do it as I am only learning the way of game developement and enjoy :)
 */

UIRenderer *uiRenderer;
SpriteRenderer *Renderer;
TextRenderer *TxtRenderer;
ParticleGenerator *Particles;
ParticleGeneratorWinArea *ParticlesWinArea;
ISoundEngine *SoundEngine = createIrrKlangDevice();

OrthographicCamera *Camera;
OrthographicCamera *UICamera;
GamePlayer *Player;

std::vector<std::string> LevelMusics;

std::vector<Slot *> Slots;
int ActiveSlot = 0;
int LastSlot = 0;

glm::vec2 lastGroundedPos(0.0f);
glm::vec2 deltaVerticalAxis(0.0f);
float cameraSpeed = 2.0f;

/**
 * Global constant
 */

const glm::vec3 primaryBackgroundColor(0.0f, 0.49f, 1.0f);
const glm::vec3 primaryGroundColor(0.0f, 0.0f, 1.0f);
const glm::vec3 titleColor(1.0f, 0.725f, 0.0f);
const glm::vec3 primaryColor(1.0f);
const glm::vec3 secondaryColor(0.839f, 0.839f, 0.839f);
const glm::vec3 hoverColor(1.0f, 0.922f, 0.631f);

const glm::vec3 blueColor(0.0f, 0.784f, 1.0f);
const glm::vec3 orangeColor(1.0f, 0.725f, 0.0f);
const glm::vec3 red(1.0f, 0.0f, 0.0f);
const glm::vec3 white(1.0f);

const glm::vec3 cameraPositionGame(-3.0f * (int)SPRITE_WIDTH, 2.0f * SPRITE_HEIGHT, 0.0f);
const glm::vec3 cameraPositionMenu(0.0f);

Game::Game(unsigned int width, unsigned int height) : WindowWidth(width), WindowHeight(height), State(GAME_MENU), FramesPerSecond(std::string("")), Keys(), Mouse(glm::vec2(0.0f)), LastPosMouse(glm::vec2(0.0f)), MouseClick(glm::bvec3(false)), MouseClickProcessed(glm::bvec3(false)), CloseWindow(false), MouseHover(false)
{
}

Game::~Game()
{
    delete Camera;
    delete Player;
    delete UICamera;
    delete Renderer;
    delete Particles;
    delete ParticlesWinArea;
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
    Camera->SetPosition(cameraPositionMenu);

    UICamera = new OrthographicCamera(frustrum);
    UICamera->SetPosition(cameraPositionMenu);

    /**************************
     ******** Textures ********
     **************************/

    ResourceManager::LoadShader("Resources/Shaders/sprite.vs", "Resources/Shaders/sprite.frag", nullptr, "sprite");
    ResourceManager::LoadShader("Resources/Shaders/particle.vs", "Resources/Shaders/particle.frag", nullptr, "particle");

    ResourceManager::GetShader("sprite").Use().SetInteger("image", 0);
    ResourceManager::GetShader("sprite").SetMatrix4("projection", Camera->GetViewProjectionMatrix());

    ResourceManager::GetShader("particle").Use().SetInteger("sprite", 0);
    ResourceManager::GetShader("particle").SetMatrix4("projection", Camera->GetViewProjectionMatrix());

    ResourceManager::LoadTexture("Resources/Textures/menu_bg_hd.png", true, "background");
    ResourceManager::LoadTexture("Resources/Textures/ground.png", true, "ground");
    ResourceManager::LoadTexture("Resources/Textures/Floor-Glow.png", true, "groundglow");

    ResourceManager::LoadTexture("Resources/Textures/Sprite-spike-top.png", true, "spike");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-little-spike.png", true, "littlespike");
    ResourceManager::LoadTexture("Resources/Textures/Circle-Jump.png", true, "circle");

    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube1-first-part.png", true, "cube1");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube1-second-part.png", true, "cube1.2");
    ResourceManager::LoadTexture("Resources/Textures/Sprite-cube1-outline.png", true, "cube1.3");

    ResourceManager::LoadTexture("Resources/Textures/level_bg.png", true, "levelbg");
    ResourceManager::LoadTexture("Resources/Textures/Arrow-right.png", true, "right");
    ResourceManager::LoadTexture("Resources/Textures/Arrow-left.png", true, "left");

    ResourceManager::LoadTexture("Resources/Textures/Play-Button.png", true, "play");
    ResourceManager::LoadTexture("Resources/Textures/Title.png", true, "title");
    ResourceManager::LoadTexture("Resources/Textures/Arrow-Green-left.png", true, "back");
    ResourceManager::LoadTexture("Resources/Textures/Decoration-Stairs-left.png", true, "decoleft");
    ResourceManager::LoadTexture("Resources/Textures/Decoration-Stairs-right.png", true, "decoright");
    ResourceManager::LoadTexture("Resources/Textures/Decoration-top.png", true, "decotop");

    ResourceManager::LoadTexture("Resources/Textures/Quit-Button.png", true, "quit");
    ResourceManager::LoadTexture("Resources/Textures/Save-Button.png", true, "save");
    ResourceManager::LoadTexture("Resources/Textures/Empty-Slot.png", true, "slot");

    ResourceManager::LoadTexture("Resources/Textures/Pause-Button.png", true, "pause");
    ResourceManager::LoadTexture("Resources/Textures/Resume-Button.png", true, "resume");
    ResourceManager::LoadTexture("Resources/Textures/Retry-Button.png", true, "retry");
    ResourceManager::LoadTexture("Resources/Textures/Levels-Button.png", true, "levels");

    ResourceManager::LoadTexture("Resources/Textures/New-Level-Button.png", true, "new");
    ResourceManager::LoadTexture("Resources/Textures/Edit-Button.png", true, "edit");
    ResourceManager::LoadTexture("Resources/Textures/Delete-Button.png", true, "delete");

    ResourceManager::LoadTexture("Resources/Textures/Dashed-Line.png", true, "line");

    ResourceManager::LoadTexture("Resources/Textures/Top-Win-Border.png", true, "winbordertop");
    ResourceManager::LoadTexture("Resources/Textures/Bottom-Win-Border.png", true, "winborderbottom");
    ResourceManager::LoadTexture("Resources/Textures/Sides-Win-Border.png", true, "winbordersides");
    ResourceManager::LoadTexture("Resources/Textures/Level-Complete-Title.png", true, "wintitle");

    ResourceManager::LoadTexture("Resources/Textures/Selection-Block.png", true, "selection");
    ResourceManager::LoadTexture("Resources/Textures/Left-Click.png", true, "leftclick");
    ResourceManager::LoadTexture("Resources/Textures/Right-Click.png", true, "rightclick");

    /**************************
     ****** SoundEngine *******
     **************************/

    SoundEngine->setSoundVolume(0.15f);

    /**************************
     ******** Renderers *******
     **************************/

    Renderer = new SpriteRenderer(ResourceManager::GetShader("sprite"));

    TxtRenderer = new TextRenderer(this->WindowWidth, this->WindowHeight);
    TxtRenderer->Load("Resources/Fonts/GeometryDash.ttf", 48);

    uiRenderer = new UIRenderer();

    Particles = new ParticleGenerator(ResourceManager::GetShader("particle"), 120);
    ParticlesWinArea = new ParticleGeneratorWinArea(ResourceManager::GetShader("particle"), 520);

    /**************************
     ********* UI MENU ********
     **************************/

    float padding = 40.0f;

    UIButton *quitButton = new UIButton(glm::vec2(this->WindowWidth - 62.0f - 50.0f, 50.0f), glm::vec2(62.0f, 59.0f));
    quitButton->setColor(glm::vec3(1.0f));
    quitButton->setShader(ResourceManager::GetShader("sprite"));
    quitButton->setTexture(new Texture2D(ResourceManager::GetTexture("quit")));
    quitButton->AddHandlerClick(
        [this]()
        {
            this->CloseWindow = true;
        });

    UIButton *playButton = new UIButton(glm::vec2(50.0f), glm::vec2(198.0f));
    playButton->setPosition(glm::vec2(this->WindowWidth / 2 - playButton->getSize().x / 2, this->WindowHeight / 2 - playButton->getSize().y / 2));
    playButton->setTexture(new Texture2D(ResourceManager::GetTexture("play")));
    playButton->setColor(glm::vec3(1.0f));
    playButton->setShader(ResourceManager::GetShader("sprite"));
    playButton->AddHandlerClick(
        [this]()
        {
            Camera->SetZoom(glm::vec2(1.0f));
            this->State = GameState::GAME_MENU_LEVEL;
        });

    UICanvas *canvasMenu = new UICanvas("Menu");

    canvasMenu->AddElement(quitButton);
    canvasMenu->AddElement(playButton);

    uiRenderer->AddCanvas(canvasMenu);

    /**************************
     ********* UI WON *********
     **************************/
    UICanvas *canvasWinInterface = new UICanvas("WinInterface");

    UIButton *retryButton1 = new UIButton(glm::vec2(this->WindowWidth / 2.0f - 150.0f, this->WindowHeight / 2.0f + 180.0f), glm::vec2(100.0f, 101.0f));
    retryButton1->setColor(glm::vec3(1.0f));
    retryButton1->setShader(ResourceManager::GetShader("sprite"));
    retryButton1->setTexture(new Texture2D(ResourceManager::GetTexture("retry")));
    retryButton1->AddHandlerClick(
        [this]()
        {
            SoundEngine->stopAllSounds();
            SoundEngine->play2D(LevelMusics[this->Level % (LevelMusics.size() + 1)].data(), false);
            this->Levels[this->Level].Reset();
            Player->Reset();
            Camera->SetPosition(glm::vec3(-6.0f * (int)SPRITE_WIDTH, (this->WindowHeight - Player->getPosition().y) * 7.4f, 0.0f));
            this->State = GameState::GAME_ACTIVE;
        });

    canvasWinInterface->AddElement(retryButton1);

    UIButton *levelsButton1 = new UIButton(glm::vec2(this->WindowWidth / 2.0f + 50.0f, this->WindowHeight / 2.0f + 180.0f), glm::vec2(100.0f, 101.0f));
    levelsButton1->setColor(glm::vec3(1.0f));
    levelsButton1->setShader(ResourceManager::GetShader("sprite"));
    levelsButton1->setTexture(new Texture2D(ResourceManager::GetTexture("levels")));
    levelsButton1->AddHandlerClick(
        [this]()
        {
            this->Levels[this->Level].Reset();
            Player->Reset();
            Camera->SetZoom(glm::vec2(1.0f));
            SoundEngine->stopAllSounds();
            SoundEngine->play2D("Resources/Audio/quit.ogg", false);
            this->State = GameState::GAME_MENU_LEVEL;
        });

    canvasWinInterface->AddElement(levelsButton1);

    uiRenderer->AddCanvas(canvasWinInterface);

    /**************************
     ******** UI INGAME ********
     **************************/

    UICanvas *canvasGameInterface = new UICanvas("Game");

    UIButton *pauseButton = new UIButton(glm::vec2(this->WindowWidth - padding - 74.0f, padding), glm::vec2(74.0f, 76.0f));
    pauseButton->setColor(glm::vec3(1.0f));
    pauseButton->setShader(ResourceManager::GetShader("sprite"));
    pauseButton->setTexture(new Texture2D(ResourceManager::GetTexture("pause")));
    pauseButton->AddHandlerClick(
        [this]()
        {
            SoundEngine->setAllSoundsPaused(true);
            this->Levels[this->Level].Pause = true;
        });

    canvasGameInterface->AddElement(pauseButton);

    uiRenderer->AddCanvas(canvasGameInterface);

    UICanvas *canvasPauseInterface = new UICanvas("Pause");

    UIButton *resumeButton = new UIButton(glm::vec2(0.0f), glm::vec2(154.0f, 156.0f));
    resumeButton->setPosition(glm::vec2((this->WindowWidth - resumeButton->getSize().x) / 2.0f, (this->WindowHeight - resumeButton->getSize().y) / 2.0f));
    resumeButton->setColor(glm::vec3(1.0f));
    resumeButton->setShader(ResourceManager::GetShader("sprite"));
    resumeButton->setTexture(new Texture2D(ResourceManager::GetTexture("resume")));
    resumeButton->AddHandlerClick(
        [this]()
        {
            SoundEngine->setAllSoundsPaused(false);
            this->Levels[this->Level].Pause = false;
        });

    canvasPauseInterface->AddElement(resumeButton);

    UIButton *retryButton = new UIButton(glm::vec2(0.0f), glm::vec2(90.0f, 91.0f));
    retryButton->setPosition(glm::vec2(resumeButton->getPosition().x - retryButton->getSize().x - 40.0f, (this->WindowHeight - retryButton->getSize().y) / 2.0f));
    retryButton->setColor(glm::vec3(1.0f));
    retryButton->setShader(ResourceManager::GetShader("sprite"));
    retryButton->setTexture(new Texture2D(ResourceManager::GetTexture("retry")));
    retryButton->AddHandlerClick(
        [this]()
        {
            SoundEngine->stopAllSounds();
            SoundEngine->play2D(LevelMusics[this->Level % (LevelMusics.size() + 1)].data(), false);
            this->Levels[this->Level].Reset();
            Player->Reset();
            Camera->SetPosition(glm::vec3(-6.0f * (int)SPRITE_WIDTH, (this->WindowHeight - Player->getPosition().y) * 7.4f, 0.0f));
        });

    canvasPauseInterface->AddElement(retryButton);

    UIButton *levelsButton = new UIButton(glm::vec2(0.0f), glm::vec2(90.0f, 91.0f));
    levelsButton->setPosition(glm::vec2(resumeButton->getPosition().x + resumeButton->getSize().x + 40.0f, (this->WindowHeight - levelsButton->getSize().y) / 2.0f));
    levelsButton->setColor(glm::vec3(1.0f));
    levelsButton->setShader(ResourceManager::GetShader("sprite"));
    levelsButton->setTexture(new Texture2D(ResourceManager::GetTexture("levels")));
    levelsButton->AddHandlerClick(
        [this]()
        {
            this->Levels[this->Level].Reset();
            Player->Reset();
            Camera->SetZoom(glm::vec2(1.0f));
            SoundEngine->stopAllSounds();
            SoundEngine->play2D("Resources/Audio/quit.ogg", false);
            this->State = GameState::GAME_MENU_LEVEL;
        });

    canvasPauseInterface->AddElement(levelsButton);

    uiRenderer->AddCanvas(canvasPauseInterface);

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

    /**
     * LevelMusics
     */

    for (const auto &entry : std::filesystem::directory_iterator("Resources/Audio/Levels/"))
    {
        LevelMusics.push_back(entry.path().string());
    }

    /**************************
     ********* Player *********
     **************************/

    glm::vec2 size(SPRITE_WIDTH, SPRITE_HEIGHT);
    glm::vec2 pos((int)SPRITE_WIDTH * -1.0f, SPRITE_HEIGHT * (SPRITE_PER_HEIGHT - 1));
    Player = new GamePlayer(pos, size, glm::vec2(SPRITE_WIDTH * 7, 0.0f), ResourceManager::GetTexture("cube1"));
    Player->Color = orangeColor;
    Player->SecondPart = ResourceManager::GetTexture("cube1.2");
    Player->SecondColor = blueColor;
    Player->Outline = ResourceManager::GetTexture("cube1.3");
    Player->OutlineColor = glm::vec3(0.0f);

    lastGroundedPos = pos;

    /**************************
     ******** UI LEVELS *******
     **************************/

    std::vector<UIText> uiLevels;

    UICanvas *canvasLevelsButtonInterface = new UICanvas("LevelsButtons");
    UICanvas *canvasLevelsInterface = new UICanvas("Levels");

    UIButton *previousLevel = new UIButton(glm::vec2(padding), glm::vec2(54.0f * 0.66f, 119.0f * 0.66f));

    previousLevel->setPosition(glm::vec2(padding + this->Level * this->WindowWidth, this->WindowHeight / 2 - previousLevel->getSize().y / 2));
    previousLevel->setColor(glm::vec3(1.0f));
    previousLevel->setShader(ResourceManager::GetShader("sprite"));
    previousLevel->setTexture(new Texture2D(ResourceManager::GetTexture("left")));

    UIButton *nextLevel = new UIButton(glm::vec2(padding), glm::vec2(54.0f * 0.66f, 119.0f * 0.66f));
    nextLevel->setPosition(glm::vec2(this->WindowWidth - nextLevel->getSize().x - padding + this->Level * this->WindowWidth, this->WindowHeight / 2 - nextLevel->getSize().y / 2));
    nextLevel->setColor(glm::vec3(1.0f));
    nextLevel->setShader(ResourceManager::GetShader("sprite"));
    nextLevel->setTexture(new Texture2D(ResourceManager::GetTexture("right")));

    nextLevel->AddHandlerClick(
        [this, previousLevel, nextLevel]()
        {
            this->Level = (this->Level + 1) > (this->Levels.size() - 1) ? 0 : this->Level + 1;

            previousLevel->setVisible(this->Level);
            nextLevel->setVisible(!(this->Level == this->Levels.size() - 1));
        });

    previousLevel->AddHandlerClick(
        [this, previousLevel, nextLevel]()
        {
            this->Level = (int)(this->Level - 1) < 0 ? (int)(this->Levels.size()) - 1 : (int)this->Level - 1;

            previousLevel->setVisible(this->Level);
            nextLevel->setVisible(!(this->Level == this->Levels.size() - 1));
        });

    previousLevel->setVisible(this->Level);
    nextLevel->setVisible(!(this->Level == this->Levels.size() - 1));

    UIButton *back = new UIButton(glm::vec2(padding + this->WindowWidth * this->Level, padding), glm::vec2(63.0f, 76.0f));
    back->setColor(glm::vec3(1.0f));
    back->setShader(ResourceManager::GetShader("sprite"));
    back->setTexture(new Texture2D(ResourceManager::GetTexture("back")));
    back->AddHandlerClick(
        [this]()
        {
            Camera->SetPosition(cameraPositionMenu);
            Camera->SetZoom(glm::vec2(1.0f));
            this->State = GAME_MENU;
        });

    UIButton *newButton = new UIButton(glm::vec2(back->getPosition().x + back->getSize().x + padding, padding), glm::vec2(74.0f, 76.0f));
    newButton->setColor(glm::vec3(1.0f));
    newButton->setShader(ResourceManager::GetShader("sprite"));
    newButton->setTexture(new Texture2D(ResourceManager::GetTexture("new")));
    newButton->AddHandlerClick(
        [this, canvasLevelsInterface, previousLevel, nextLevel]()
        {
            GameLevel level;
            level.AddGroundTiles(this->WindowWidth, this->WindowHeight);
            this->Levels.push_back(level);
            this->Level = this->Levels.size() - 1;

            // Create UI Level
            int i = this->Levels.size() - 1;

            UIButton *lvlButton = new UIButton(new UIText("Level " + std::to_string(i + 1), 1.0f, TxtRenderer));
            lvlButton->setPadding(glm::vec2(250.0f, 70.0f));
            lvlButton->setPosition(glm::vec2(this->WindowWidth / 2 - lvlButton->getText()->getSize().x / 2 + this->WindowWidth * i, this->WindowHeight / 2 - lvlButton->getText()->getSize().y / 2));
            lvlButton->setColor(glm::vec3(1.0f));
            lvlButton->setShader(ResourceManager::GetShader("sprite"));
            lvlButton->setTexture(new Texture2D(ResourceManager::GetTexture("levelbg")));
            lvlButton->AddHandlerClick(
                [this, i]()
                {
                    this->Level = i;
                    this->Levels[this->Level].Reset();
                    Player->Reset();
                    Camera->SetPosition(glm::vec3(-6.0f * (int)SPRITE_WIDTH, (this->WindowHeight - Player->getPosition().y) * 7.4f, 0.0f));
                    Camera->SetZoom(glm::vec2(0.55f));
                    deltaVerticalAxis = glm::vec2(0.0f);
                    // SoundEngine->play2D("Resources/Audio/play.ogg", false);
                    SoundEngine->play2D(LevelMusics[i % (LevelMusics.size() - 1)].data(), false);
                    this->State = GameState::GAME_ACTIVE;
                });

            canvasLevelsInterface->AddElement(lvlButton);

            UIButton *editButton = new UIButton(glm::vec2(lvlButton->getPosition().x + lvlButton->getSize().x - 148.0f * 2.0f - 10.0f, lvlButton->getPosition().y + lvlButton->getSize().y + 10.0f), glm::vec2(148.0f, 50.0f));
            editButton->setColor(glm::vec3(1.0f));
            editButton->setShader(ResourceManager::GetShader("sprite"));
            editButton->setTexture(new Texture2D(ResourceManager::GetTexture("edit")));
            editButton->AddHandlerClick(
                [this, i]()
                {
                    this->Level = i;
                    Camera->SetPosition(cameraPositionGame);
                    Camera->SetZoom(glm::vec2(1.0f));
                    this->State = GameState::GAME_EDITOR;
                });

            canvasLevelsInterface->AddElement(editButton);

            UIButton *deleteButton = new UIButton(glm::vec2(lvlButton->getPosition().x + lvlButton->getSize().x - 148.0f, lvlButton->getPosition().y + lvlButton->getSize().y + 10.0f), glm::vec2(148.0f, 50.0f));
            deleteButton->setColor(glm::vec3(1.0f));
            deleteButton->setShader(ResourceManager::GetShader("sprite"));
            deleteButton->setTexture(new Texture2D(ResourceManager::GetTexture("delete")));
            deleteButton->AddHandlerClick(
                [this, i, previousLevel, nextLevel, canvasLevelsInterface]()
                {
                    this->Level = i;
                    if (!this->Levels.empty())
                    {
                        this->Levels[this->Level].Delete();
                        this->Levels.erase(this->Levels.begin() + this->Level);
                    }

                    this->Level = (int)(this->Level - 1) < 0 ? 0 : (int)this->Level - 1;

                    if (this->Levels.empty())
                    {
                        canvasLevelsInterface->ClearElements();
                        previousLevel->setVisible(false);
                        nextLevel->setVisible(false);
                    }
                    else
                    {
                        previousLevel->setVisible(this->Level);
                        nextLevel->setVisible(!(this->Level == this->Levels.size() - 1));
                    }
                });

            canvasLevelsInterface->AddElement(deleteButton);

            Camera->SetPosition(cameraPositionGame);
            Camera->SetZoom(glm::vec2(1.0f));
            this->State = GAME_EDITOR;
        });

    canvasLevelsButtonInterface->AddElement(nextLevel);
    canvasLevelsButtonInterface->AddElement(previousLevel);
    canvasLevelsButtonInterface->AddElement(back);
    canvasLevelsButtonInterface->AddElement(newButton);

    uiRenderer->AddCanvas(canvasLevelsButtonInterface);

    for (int i = 0; i < this->Levels.size(); i++)
    {
        UIButton *lvlButton = new UIButton(new UIText("Level " + std::to_string(i + 1), 1.0f, TxtRenderer));
        lvlButton->setPadding(glm::vec2(250.0f, 70.0f));
        lvlButton->setPosition(glm::vec2(this->WindowWidth / 2 - lvlButton->getText()->getSize().x / 2 + this->WindowWidth * i, this->WindowHeight / 2 - lvlButton->getText()->getSize().y / 2));
        lvlButton->setColor(glm::vec3(1.0f));
        lvlButton->setShader(ResourceManager::GetShader("sprite"));
        lvlButton->setTexture(new Texture2D(ResourceManager::GetTexture("levelbg")));
        lvlButton->AddHandlerClick(
            [this, i]()
            {
                this->Level = i;
                this->Levels[this->Level].Reset();
                Player->Reset();
                Camera->SetPosition(glm::vec3(-6.0f * (int)SPRITE_WIDTH, (this->WindowHeight - Player->getPosition().y) * 7.4f, 0.0f));
                Camera->SetZoom(glm::vec2(0.55f));
                deltaVerticalAxis = glm::vec2(0.0f);
                SoundEngine->play2D("Resources/Audio/play.ogg", false);
                SoundEngine->play2D(LevelMusics[i % (LevelMusics.size() - 1)].data(), false);
                this->State = GameState::GAME_ACTIVE;
            });

        canvasLevelsInterface->AddElement(lvlButton);

        UIButton *editButton = new UIButton(glm::vec2(lvlButton->getPosition().x + lvlButton->getSize().x - 148.0f * 2.0f - 10.0f, lvlButton->getPosition().y + lvlButton->getSize().y + 10.0f), glm::vec2(148.0f, 50.0f));
        editButton->setColor(glm::vec3(1.0f));
        editButton->setShader(ResourceManager::GetShader("sprite"));
        editButton->setTexture(new Texture2D(ResourceManager::GetTexture("edit")));
        editButton->AddHandlerClick(
            [this, i]()
            {
                this->Level = i;
                Camera->SetPosition(cameraPositionGame);
                Camera->SetZoom(glm::vec2(1.0f));
                this->State = GameState::GAME_EDITOR;
            });

        canvasLevelsInterface->AddElement(editButton);

        UIButton *deleteButton = new UIButton(glm::vec2(lvlButton->getPosition().x + lvlButton->getSize().x - 148.0f, lvlButton->getPosition().y + lvlButton->getSize().y + 10.0f), glm::vec2(148.0f, 50.0f));
        deleteButton->setColor(glm::vec3(1.0f));
        deleteButton->setShader(ResourceManager::GetShader("sprite"));
        deleteButton->setTexture(new Texture2D(ResourceManager::GetTexture("delete")));
        deleteButton->AddHandlerClick(
            [this, i, previousLevel, nextLevel, canvasLevelsInterface]()
            {
                this->Level = i;
                if (!this->Levels.empty())
                {
                    this->Levels[this->Level].Delete();
                    this->Levels.erase(this->Levels.begin() + this->Level);
                }

                this->Level = (int)(this->Level - 1) < 0 ? 0 : (int)this->Level - 1;

                if (this->Levels.empty())
                {
                    canvasLevelsInterface->ClearElements();
                    previousLevel->setVisible(false);
                    nextLevel->setVisible(false);
                }
                else
                {
                    previousLevel->setVisible(this->Level);
                    nextLevel->setVisible(!(this->Level == this->Levels.size() - 1));
                }
            });

        canvasLevelsInterface->AddElement(deleteButton);
    }

    uiRenderer->AddCanvas(canvasLevelsInterface);

    /**************************
     ******** UI EDITOR *******
     **************************/

    UICanvas *canvasEditorInterface = new UICanvas("Editor");

    UIButton *backButton = new UIButton(glm::vec2(padding), glm::vec2(63.0f, 76.0f));
    backButton->setColor(glm::vec3(1.0f));
    backButton->setShader(ResourceManager::GetShader("sprite"));
    backButton->setTexture(new Texture2D(ResourceManager::GetTexture("back")));
    backButton->AddHandlerClick(
        [this, previousLevel, nextLevel]()
        {
            Camera->SetPosition(cameraPositionMenu);
            Camera->SetZoom(glm::vec2(1.0f));
            previousLevel->setVisible(this->Level);
            nextLevel->setVisible(!(this->Level == this->Levels.size() - 1));
            this->State = GAME_MENU_LEVEL;
        });

    UIButton *saveButton = new UIButton(glm::vec2(backButton->getPosition().x + backButton->getSize().x + padding, padding), glm::vec2(74.0f, 76.0f));
    saveButton->setColor(glm::vec3(1.0f));
    saveButton->setShader(ResourceManager::GetShader("sprite"));
    saveButton->setTexture(new Texture2D(ResourceManager::GetTexture("save")));
    saveButton->AddHandlerClick(
        [this]()
        {
            if (this->Levels[this->Level].Filepath.empty())
            {
                uint64_t ms = duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
                auto filepath = std::string("Resources/Levels/" + std::to_string(ms) + ".xml");
                std::cout << "Filepath was empty, created random name." << std::endl;
                this->Levels[this->Level].Filepath = filepath;
            }

            this->Levels[this->Level].Save(this->WindowWidth, this->WindowHeight);
        });

    canvasEditorInterface->AddElement(backButton);
    canvasEditorInterface->AddElement(saveButton);

    uiRenderer->AddCanvas(canvasEditorInterface);

    float margin = 20.0f;
    auto tilesetSize = TILESET.size();
    glm::vec2 sizeContainer(60.0f, tilesetSize * 60.0f + tilesetSize - 1 * margin);

    for (int i = 0; i < tilesetSize; i++)
    {
        auto tile = TILESET.at((TileCode)i);

        glm::vec2 position(padding, this->WindowHeight / 2.0f - sizeContainer.y / 2.0f + i * (60.0f + margin));
        Slot *slotItem = new Slot(position, glm::vec2(60.0f), i);
        slotItem->SetItem(Renderer, new Texture2D(ResourceManager::GetTexture(tile.TextureID)));
        if (i == 0)
            slotItem->SetSelected(true);
        slotItem->AddHandlerClick(
            [i]()
            {
                ActiveSlot = i;
            });
        Slots.push_back(slotItem);
    }
}

void Game::ProcessInput(float dt)
{
    if (this->State == GAME_MENU)
    {
        bool atLeastOne = false;

        auto elements = uiRenderer->GetCanvas("Menu")->GetElements();

        for (auto &element : elements)
        {
            UIButton *elementButton = dynamic_cast<UIButton *>(element);
            if (elementButton)
            {
                if (CheckCollision(this->Mouse, elementButton->getPosition(), elementButton->getSize()))
                {
                    atLeastOne = true;
                    elementButton->setHover(true);

                    if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                    {
                        elementButton->setHover(false);
                        elementButton->HandleClick();
                        atLeastOne = false;
                        this->MouseClickProcessed[0] = true;
                        break;
                    }
                }
                else
                {
                    elementButton->setHover(false);
                }
            }
        }

        this->MouseHover = atLeastOne;
    }
    else if (this->State == GAME_MENU_LEVEL)
    {
        bool atLeastOne = false;

        auto elements = uiRenderer->GetCanvas("Levels")->GetElements();

        for (auto &element : elements)
        {
            UIButton *elementButton = dynamic_cast<UIButton *>(element);
            if (elementButton)
            {
                if (CheckCollision(this->Mouse + glm::vec2(Camera->GetPosition()), elementButton->getPosition(), elementButton->getSize()))
                {
                    if (elementButton->getVisible())
                        atLeastOne = true;

                    elementButton->setHover(true);

                    if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                    {
                        elementButton->HandleClick();
                        atLeastOne = false;
                        elementButton->setHover(false);
                        this->MouseClickProcessed[0] = true;
                    }
                }
                else
                {
                    elementButton->setHover(false);
                }
            }
        }

        elements = uiRenderer->GetCanvas("LevelsButtons")->GetElements();

        for (auto &element : elements)
        {
            UIButton *elementButton = dynamic_cast<UIButton *>(element);
            if (elementButton)
            {
                if (CheckCollision(this->Mouse + glm::vec2(UICamera->GetPosition()), elementButton->getPosition(), elementButton->getSize()))
                {
                    if (elementButton->getVisible())
                        atLeastOne = true;

                    elementButton->setHover(true);

                    if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                    {
                        elementButton->HandleClick();
                        atLeastOne = false;
                        elementButton->setHover(false);
                        this->MouseClickProcessed[0] = true;
                    }
                }
                else
                {
                    elementButton->setHover(false);
                }
            }
        }

        // Change cursor either pointer or default
        this->MouseHover = atLeastOne;
    }
    else if (this->State == GAME_ACTIVE)
    {
        if (this->Keys[GLFW_KEY_SPACE] && !this->KeysProcessed[GLFW_KEY_SPACE])
        {
            if (!Player->IsJumping())
            {
                Player->Jump();
            }
            else
            {
                if (Player->DoubleJump())
                {
                    Player->Jump();
                    Player->CanJump(false);
                }
            }

            this->KeysProcessed[GLFW_KEY_SPACE] = true;
        }

        if (!(this->Levels[this->Level].Pause))
        {
            bool atLeastOne = false;

            auto elements = uiRenderer->GetCanvas("Game")->GetElements();

            for (auto &element : elements)
            {
                UIButton *elementButton = dynamic_cast<UIButton *>(element);
                if (elementButton)
                {
                    if (CheckCollision(this->Mouse + glm::vec2(UICamera->GetPosition()), elementButton->getPosition(), elementButton->getSize()))
                    {
                        if (elementButton->getVisible())
                            atLeastOne = true;

                        elementButton->setHover(true);

                        if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                        {
                            elementButton->HandleClick();
                            elementButton->setHover(false);
                            this->MouseClickProcessed[0] = true;
                        }
                    }
                    else
                    {
                        elementButton->setHover(false);
                    }
                }
            }

            this->MouseHover = atLeastOne;
        }
        else
        {
            bool atLeastOne = false;

            auto elements = uiRenderer->GetCanvas("Pause")->GetElements();

            for (auto &element : elements)
            {
                UIButton *elementButton = dynamic_cast<UIButton *>(element);
                if (elementButton)
                {
                    if (CheckCollision(this->Mouse + glm::vec2(UICamera->GetPosition()), elementButton->getPosition(), elementButton->getSize()))
                    {
                        if (elementButton->getVisible())
                            atLeastOne = true;

                        elementButton->setHover(true);

                        if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                        {
                            elementButton->HandleClick();
                            elementButton->setHover(false);
                            this->MouseClickProcessed[0] = true;
                        }
                    }
                    else
                    {
                        elementButton->setHover(false);
                    }
                }
            }

            this->MouseHover = atLeastOne;
        }
    }
    else if (this->State == GAME_WON)
    {
        bool atLeastOne = false;

        auto elements = uiRenderer->GetCanvas("WinInterface")->GetElements();

        for (auto &element : elements)
        {
            UIButton *elementButton = dynamic_cast<UIButton *>(element);
            if (elementButton)
            {
                if (CheckCollision(this->Mouse + glm::vec2(UICamera->GetPosition()), elementButton->getPosition(), elementButton->getSize()))
                {
                    if (elementButton->getVisible())
                        atLeastOne = true;

                    elementButton->setHover(true);

                    if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                    {
                        elementButton->HandleClick();
                        elementButton->setHover(false);
                        this->MouseClickProcessed[0] = true;
                    }
                }
                else
                {
                    elementButton->setHover(false);
                }
            }
        }

        this->MouseHover = atLeastOne;
    }
    else if (this->State == GAME_EDITOR)
    {
        bool atLeastOne = false;
        auto elements = uiRenderer->GetCanvas("Editor")->GetElements();

        for (auto &element : elements)
        {
            UIButton *elementButton = dynamic_cast<UIButton *>(element);
            if (elementButton)
            {
                if (CheckCollision(this->Mouse + glm::vec2(UICamera->GetPosition()), elementButton->getPosition(), elementButton->getSize()))
                {
                    if (elementButton->getVisible())
                        atLeastOne = true;

                    elementButton->setHover(true);

                    if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                    {
                        elementButton->HandleClick();
                        elementButton->setHover(false);
                        this->MouseClickProcessed[0] = true;
                        return;
                    }
                }
                else
                {
                    elementButton->setHover(false);
                }
            }
        }

        for (auto slot : Slots)
        {
            if (CheckCollision(this->Mouse + glm::vec2(UICamera->GetPosition()), slot->GetPosition(), slot->GetSize()))
            {
                atLeastOne = true;
                if (this->MouseClick[0] && !this->MouseClickProcessed[0])
                {
                    slot->HandleClick();
                    this->MouseClickProcessed[0] = true;
                }
            }
        }

        this->MouseHover = atLeastOne;

        if (this->MouseClick[0] && !this->MouseClickProcessed[0])
        {
            int mouseX = static_cast<int>((this->Mouse[0] + Camera->GetPosition().x) / SPRITE_WIDTH); // cast unnecessary but here we go
            int mouseY = static_cast<int>((this->Mouse[1] + Camera->GetPosition().y) / SPRITE_HEIGHT);
            if (mouseX < 0)
                return;

            if (mouseY > (SPRITE_PER_HEIGHT - 1))
                mouseY = SPRITE_PER_HEIGHT - 1;

            glm::vec2 pos(mouseX * (int)SPRITE_WIDTH, mouseY * (int)SPRITE_HEIGHT);
            glm::vec2 size(SPRITE_WIDTH, SPRITE_HEIGHT);
            glm::vec3 color(1.0f);

            auto tile = TILESET.at((TileCode)ActiveSlot);

            std::shared_ptr<GameObstacle> gameObj = std::make_shared<GameObstacle>(pos, size, glm::vec2(0.0f), ResourceManager::GetTexture(tile.TextureID), (TileCode)ActiveSlot);
            gameObj->Color = color;
            gameObj->setSolid(tile.Solid);
            gameObj->setDangerous(tile.Dangerous);

            this->Levels[this->Level].Tiles[std::make_pair(mouseX, mouseY)] = gameObj;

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

        if (this->MouseClick[2])
        {
            glm::vec3 dir(this->LastPosMouse.x - this->Mouse.x, 0.0f, 0.0f);
            Camera->SetPosition(Camera->GetPosition() + dir);

            this->MouseClickProcessed[2] = true;
        }

        this->LastPosMouse = this->Mouse;
    }
}

void Game::Update(float dt)
{
    this->FramesPerSecond = "FPS: " + std::to_string(int(std::ceil(1.0f / dt)));
    ((UIText *)uiRenderer->GetCanvas("Debug")->GetElement(0))->setContent(this->FramesPerSecond); // FPS Text
    // ((UIText *)uiRenderer->GetCanvas("Debug")->GetElement(1))->setContent(std::string(std::to_string(this->Mouse.x) + ", " + std::to_string(this->Mouse.y))); // Mouse Position Text

    if (this->State == GAME_ACTIVE)
    {
        if (!(this->Levels[this->Level].Pause))
        {
            if (Player->IsDead())
            {
                if (!Player->IsDeathProcessed())
                {
                    Particles->Stop();
                    Particles->ChangeState(Animation::DEATH);
                    Particles->Start();
                    Player->setDeathProcessed(true);
                    SoundEngine->play2D("Resources/Audio/explode.ogg", false);
                }

                if (Player->getDeathTimer() <= 0.0f)
                {
                    this->Levels[this->Level].Reset();
                    Player->Reset();
                    SoundEngine->stopAllSounds();
                    SoundEngine->play2D(LevelMusics[this->Level % (LevelMusics.size() + 1)].data(), false);
                    Camera->SetPosition(glm::vec3(-6.0f * (int)SPRITE_WIDTH, (this->WindowHeight - Player->getPosition().y) * 7.4f, 0.0f));
                    Particles->ChangeState(Animation::TRAIL);
                }

                Player->Update(dt);
                Particles->Update(dt, *Player, 0, glm::vec2(0.0f)); // 3rd and 4th doesn't matter here
            }
            else
            {
                glm::vec2 lastPosition = Player->getPosition();
                Player->Update(dt);
                glm::vec2 newPosition = Player->getPosition();
                glm::vec2 deltaPosition = newPosition - lastPosition;

                Particles->Update(dt, *Player, 2, glm::vec2(-10.0f, Player->Size.y - 6.0f));
                if (Player->IsJumping())
                    Particles->Stop();
                else
                    Particles->Start(Animation::TRAIL);

                glm::vec3 newPositionCamera = glm::vec3(Camera->GetPosition().x + deltaPosition.x, Camera->GetPosition().y + deltaPosition.y, Camera->GetPosition().z);
                newPositionCamera.y = glm::mix(Camera->GetPosition().y, newPositionCamera.y, 0.3f);

                float sizeLevel = this->Levels[this->Level].GetEndLevel()->Position.x;
                if (newPositionCamera.x + this->WindowWidth * 0.55f < sizeLevel)
                    Camera->SetPosition(newPositionCamera);
                else
                    Camera->SetPosition(glm::vec3(Camera->GetPosition().x, newPositionCamera.y, Camera->GetPosition().z));

                // Check collision player's neighbours
                // This is horrible to read but I don't want to use a loop, I need control over each tile

                int playerCenterX = static_cast<int>((Player->getPosition().x + (Player->Size.x / 2.0f)) / SPRITE_WIDTH);
                int playerCenterY = static_cast<int>((Player->getPosition().y + (Player->Size.y / 2.0f)) / SPRITE_HEIGHT);

                std::shared_ptr<GameObstacle> somethingUnder = nullptr;

                // Bottom (in Tiles)
                auto it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX, playerCenterY + 1));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;

                    if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                    {
                        Player->CanJump(true);
                        obj->setInteracted(true);
                    }

                    if (obj->IsSolid())
                    {
                        somethingUnder = obj;
                    }
                }
                // Bottom (in Grounds)
                it = this->Levels[this->Level].Grounds.find(std::make_pair(playerCenterX, playerCenterY + 1));
                if (it != this->Levels[this->Level].Grounds.end())
                {
                    auto obj = it->second;

                    if (obj->IsSolid())
                    {
                        somethingUnder = obj;
                    }
                }

                // Bottom left
                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX - 1, playerCenterY + 1));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;

                    if (obj->IsSolid() && !somethingUnder)
                    {
                        auto d = somethingUnder;

                        if (CheckCollision(Player->Position, Player->Size, obj->Position, obj->Size + 8.0f))
                        {
                            somethingUnder = obj;
                        }
                    }
                }

                // Center (itself)

                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX, playerCenterY));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;
                    if (CheckCollision(Player->Position, Player->Size, obj->Position, obj->Size))
                    {
                        if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                        {
                            Player->CanJump(true);
                            obj->setInteracted(true);
                        }

                        if (obj->IsSolid() || obj->IsDangerous())
                        {
                            Player->Die();
                            return;
                        }
                    }
                }

                // Right Top
                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX + 1, playerCenterY - 1));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;
                    if (CheckCollision(Player->Position + glm::vec2(0.0f, 1.0f), Player->Size + glm::vec2(0.0f, -1.0f), obj->Position, obj->Size)) // Add/Minus one is to get rid of odd case
                    {
                        if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                        {
                            Player->CanJump(true);
                            obj->setInteracted(true);
                        }

                        if (obj->IsSolid() || obj->IsDangerous())
                        {
                            Player->Die();
                            return;
                        }
                    }
                }

                // Right
                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX + 1, playerCenterY));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;

                    if (CheckCollision(Player->Position, Player->Size, obj->Position, obj->Size))
                    {
                        if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                        {
                            Player->CanJump(true);
                            obj->setInteracted(true);
                        }

                        if (obj->IsSolid() || obj->IsDangerous())
                        {
                            Player->Die();
                            return;
                        }
                    }
                }

                // Right Bottom
                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX + 1, playerCenterY + 1));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;
                    if (CheckCollision(Player->Position, Player->Size, obj->Position, obj->Size))
                    {
                        if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                        {
                            Player->CanJump(true);
                            obj->setInteracted(true);
                        }
                    }
                }

                // Top
                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX, playerCenterY - 1));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;

                    if (CheckCollision(Player->Position + glm::vec2(0.0f, 1.0f), Player->Size + glm::vec2(0.0f, -1.0f), obj->Position, obj->Size))
                    {
                        if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                        {
                            Player->CanJump(true);
                            obj->setInteracted(true);
                        }

                        if (obj->IsSolid() || obj->IsDangerous())
                        {
                            Player->Die();
                            return;
                        }
                    }
                }

                // Left - to give some space for the player to double jump
                it = this->Levels[this->Level].Tiles.find(std::make_pair(playerCenterX - 1, playerCenterY));
                if (it != this->Levels[this->Level].Tiles.end())
                {
                    auto obj = it->second;

                    if (CheckCollision(Player->Position, Player->Size, obj->Position, obj->Size))
                    {
                        if (obj->getType() == TileCode::CIRCLE && !obj->IsInteracted())
                        {
                            Player->CanJump(true);
                            obj->setInteracted(true);
                        }
                    }
                }

                if (Player->getPosition().x + Player->Size.x > sizeLevel - 200.0f)
                {
                    Player->setWin(true);
                }

                if (Player->getPosition().x + Player->Size.x > sizeLevel)
                {
                    this->Levels[this->Level].Win = true;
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
                    SoundEngine->play2D("Resources/Audio/win.ogg", false);
                    this->State = GAME_WON;
                }
            }

            ParticlesWinArea->Update(dt, *this->Levels[this->Level].GetEndLevel(), 2, glm::vec2(0.0f));
        }
    }
    else if (this->State == GAME_MENU_LEVEL)
    {
        Camera->SetPosition(glm::mix(Camera->GetPosition(), glm::vec3(this->WindowWidth * this->Level, 0.0f, 0.0f), 0.1f));
    }
    else if (this->State == GAME_EDITOR)
    {
        // ParticlesWinArea->Update(dt, *this->Levels[this->Level].GetEndLevel(), 2, glm::vec2(0.0f));
        if (LastSlot != ActiveSlot)
        {
            for (auto slot : Slots)
            {
                slot->SetSelected((ActiveSlot == slot->ItemID));
            }

            LastSlot = ActiveSlot;
        }
    }
}

void Game::Render()
{
    if (this->State == GAME_MENU)
    {
        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("background"), glm::vec2(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f), glm::vec2(this->WindowWidth, this->WindowWidth), 0.0f, primaryBackgroundColor);
        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("title"), glm::vec2(this->WindowWidth / 2.0f - 319.5f, 100.0f), glm::vec2(639.0f, 78.0f), 0.0f, glm::vec3(1.0f));
        uiRenderer->Render(std::string("Menu"), *UICamera);
    }
    else if (this->State == GAME_MENU_LEVEL)
    {
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("background"), glm::vec2(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f), glm::vec2(this->WindowWidth, this->WindowWidth), 0.0f, primaryBackgroundColor);

        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("decoleft"), glm::vec2(0.0f, this->WindowHeight - 142.0f), glm::vec2(143.0f, 142.0f), 0.0f, glm::vec3(1.0f));
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("decoright"), glm::vec2((this->WindowWidth - 143.0f), this->WindowHeight - 142.0f), glm::vec2(143.0f, 142.0f), 0.0f, glm::vec3(1.0f));
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("decotop"), glm::vec2((this->WindowWidth - 409.0f) / 2.0f, 0.0f), glm::vec2(409.0f, 43.0f), 0.0f, glm::vec3(1.0f));

        uiRenderer->Render(std::string("Levels"), *Camera);
        uiRenderer->Render(std::string("LevelsButtons"), *UICamera);
    }
    else if (this->State == GAME_ACTIVE || this->State == GAME_WON)
    {
        glm::vec2 sizeB(this->WindowWidth, this->WindowWidth);
        glm::vec2 posB(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f);

        float sizeLevel = this->Levels[this->Level].GetEndLevel()->Position.x;
        int numberBG = ceil(sizeLevel / sizeB.x);

        for (int i = -1; i < numberBG; i++)
        {
            Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("background"), glm::vec2(i * sizeB.x, posB.y), sizeB, 0.0f, primaryBackgroundColor);
        }

        this->Levels[this->Level].Draw(*Renderer, *Camera);

        Renderer->setGlow(true);
        glm::vec2 size(783.0f * 0.6f, 2.0f * 0.6f);
        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("groundglow"), glm::vec2(Camera->GetPosition().x + 50.0f, SPRITE_HEIGHT * SPRITE_PER_HEIGHT - size.y), size);
        Renderer->setGlow(false);

        Particles->Draw(*Camera);
        ParticlesWinArea->Draw(*Camera);
        Player->Draw(*Renderer, *Camera);
        uiRenderer->Render(std::string("Debug"), *UICamera);

        if (this->Levels[this->Level].Pause)
        {
            glm::vec2 sizeBG(1280.0f * 0.85f, 358.0f * 0.85f);
            Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("levelbg"), glm::vec2((this->WindowWidth - sizeBG.x) / 2.0f, (this->WindowHeight - sizeBG.y) / 2.0f), sizeBG, 0.0f, primaryBackgroundColor);
            uiRenderer->Render(std::string("Pause"), *UICamera);
        }
        else
        {
            uiRenderer->Render(std::string("Game"), *UICamera);
        }
    }
    else if (this->State == GAME_EDITOR)
    {
        glm::vec2 sizeB(this->WindowWidth, this->WindowWidth);
        glm::vec2 posB(0.0f, ((this->WindowWidth - this->WindowHeight) * -1.0f) / 2.0f);

        float sizeLevel = this->Levels[this->Level].GetEndLevel()->Position.x;
        int numberBG = ceil(sizeLevel / sizeB.x);

        for (int i = -1; i < numberBG; i++)
        {
            Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("background"), glm::vec2(i * sizeB.x, posB.y), sizeB, 0.0f, primaryBackgroundColor);
        }

        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("line"), glm::vec2(0.0f), glm::vec2(5.0f, this->WindowHeight));

        this->Levels[this->Level].Draw(*Renderer, *Camera);

        int mouseX = static_cast<int>((this->Mouse[0] + Camera->GetPosition().x) / SPRITE_WIDTH);
        int mouseY = static_cast<int>((this->Mouse[1] + Camera->GetPosition().y) / SPRITE_HEIGHT);

        if ((this->Mouse[0] + Camera->GetPosition().x) < 0)
            mouseX -= 1;

        if (mouseY > (SPRITE_PER_HEIGHT - 1))
            mouseY = SPRITE_PER_HEIGHT - 1;

        Renderer->DrawSprite(*Camera, ResourceManager::GetTexture("selection"), glm::vec2(mouseX * (int)SPRITE_WIDTH, mouseY * (int)SPRITE_HEIGHT), glm::vec2(SPRITE_WIDTH, SPRITE_HEIGHT), 0.0f, mouseX < 0 ? red : white);

        uiRenderer->Render(std::string("Editor"), *UICamera);

        for (auto slot : Slots)
        {
            slot->Render(*UICamera);
        }

        auto LastSlot = Slots[Slots.size() - 1];

        glm::vec2 pos(LastSlot->GetPosition().x + LastSlot->GetSize().x / 2.0f, LastSlot->GetPosition().y + LastSlot->GetSize().y);

        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("leftclick"), glm::vec2(pos.x - 31.0f, pos.y + 40.0f), glm::vec2(62.0f));
        UIText txt("PLACE", 0.6f, TxtRenderer);
        txt.setColor(primaryColor);
        txt.setPosition(glm::vec2(pos.x + 31.0f + 20.0f, pos.y + 40.0f + 31.0f));
        txt.Render(*UICamera);

        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("rightclick"), glm::vec2(pos.x - 31.0f, pos.y + 62.0f + 60.0f), glm::vec2(62.0f));
        UIText txt2("DELETE", 0.6f, TxtRenderer);
        txt2.setColor(primaryColor);
        txt2.setPosition(glm::vec2(pos.x + 31.0f + 20.0f, pos.y + 60.0f + 31.0f + 62.0f));
        txt2.Render(*UICamera);
    }

    if (this->State == GAME_WON)
    {
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("levelbg"), glm::vec2((this->WindowWidth - 750.0f) / 2.0f, (this->WindowHeight - 400.0f) / 2.0f), glm::vec2(750.0f, 430.0f));

        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("winbordersides"), glm::vec2(this->WindowWidth / 2.0f + 342.0f, this->WindowHeight / 2.0f - 152.0f), glm::vec2(40.0f, 367.0f));         // Right
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("winbordersides"), glm::vec2(this->WindowWidth / 2.0f - 380.0f, this->WindowHeight / 2.0f - 152.0f), glm::vec2(40.0f, 367.0f), 180.0f); // Left
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("winbordertop"), glm::vec2((this->WindowWidth - 788.0f) / 2.0f, this->WindowHeight / 2.0f - 200.0f), glm::vec2(788.0f, 72.0f));
        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("winborderbottom"), glm::vec2((this->WindowWidth - 778.0f) / 2.0f, this->WindowHeight / 2.0f + 200.0f), glm::vec2(778.0f, 62.0f));

        Renderer->DrawSprite(*UICamera, ResourceManager::GetTexture("wintitle"), glm::vec2((this->WindowWidth - 500.0f) / 2.0f, (this->WindowHeight) / 2.0f), glm::vec2(500.0f, 57.0f));

        uiRenderer->Render(std::string("WinInterface"), *UICamera);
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
    bool intersectX = point.x > posBox.x && point.x < (posBox.x + sizeBox.x);
    bool intersectY = point.y > posBox.y && point.y < (posBox.y + sizeBox.y);

    return (intersectX && intersectY);
}

bool Game::CheckCollision(glm::vec2 posBoxA, glm::vec2 sizeBoxA, glm::vec2 posBoxB, glm::vec2 sizeBoxB)
{
    float aMinX = posBoxA.x;
    float aMaxX = posBoxA.x + sizeBoxA.x;
    float aMinY = posBoxA.y;
    float aMaxY = posBoxA.y + sizeBoxA.y;

    float bMinX = posBoxB.x;
    float bMaxX = posBoxB.x + sizeBoxB.x;
    float bMinY = posBoxB.y;
    float bMaxY = posBoxB.y + sizeBoxB.y;

    bool collisionX = aMinX <= bMaxX && aMaxX >= bMinX;
    bool collisionY = aMinY <= bMaxY && aMaxY >= bMinY;

    return (collisionX && collisionY);
}