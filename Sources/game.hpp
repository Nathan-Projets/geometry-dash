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

    // Inputs
    bool Keys[1024];
    bool KeysProcessed[1024];

private:
    unsigned int WindowWidth, WindowHeight;
};

#endif