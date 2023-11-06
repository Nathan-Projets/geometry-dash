#ifndef GAME_HPP
#define GAME_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

// Fonts loading
#include <ft2build.h>
#include FT_FREETYPE_H

// Audio Engine
#include "irrKlang.h"
using namespace irrklang;

#include "particle_generator_win_area.hpp"
#include "orthographic_camera.hpp"
#include "particle_generator.hpp"
#include "resource_manager.hpp"
#include "sprite_renderer.hpp"
#include "text_renderer.hpp"
#include "ui_renderer.hpp"
#include "ui_button.hpp"
#include "ui_text.hpp"

#include "rectangle.hpp"

#include "slot_inventory.hpp"
#include "game_obstacle.hpp"
#include "game_player.hpp"
#include "game_level.hpp"

#include <chrono>
using namespace std::chrono;
#include <vector>

enum GameState
{
    GAME_MENU,
    GAME_MENU_LEVEL,
    GAME_EDITOR,
    GAME_ACTIVE,
    GAME_WON,
};

enum Direction
{
    UP,
    RIGHT,
    DOWN,
    LEFT
};

class Game
{
public:
    Game(unsigned int width, unsigned int height);
    ~Game();

    // initialize game state (load all shaders/textures/levels)
    void Init();

    // game loop

    void ProcessInput(float dt);
    void Update(float dt);
    void Render();

    bool CheckCollision(glm::vec2 point, glm::vec2 posBox, glm::vec2 sizeBox);                         // Collision AABB - POINT / BOX
    bool CheckCollision(glm::vec2 posBoxA, glm::vec2 sizeBoxA, glm::vec2 posBoxB, glm::vec2 sizeBoxB); // Collision AABB - BOX / BOX
    Direction VectorDirection(glm::vec2 target);

    // Inputs
    bool Keys[1024];
    bool KeysProcessed[1024];
    glm::vec2 Mouse, LastPosMouse;
    bool MouseHover;
    // [0] is Left click and [1] is Right click
    glm::bvec3 MouseClick;
    glm::bvec3 MouseClickProcessed;

    bool CloseWindow;

    // Levels
    std::vector<GameLevel> Levels;
    unsigned int Level;

private:
    unsigned int WindowWidth, WindowHeight;
    GameState State;
    std::string FramesPerSecond;

public:
};

#endif