#ifndef GAME_LEVEL_HPP
#define GAME_LEVEL_HPP

#include "env.hpp"

#include <vector>
#include <fstream>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "rapidxml.hpp"
using namespace rapidxml;

#include "game_object.hpp"
#include "sprite_renderer.hpp"
#include "resource_manager.hpp"

struct Bloc {
    float x, y;
    std::string textureID;
};


class GameLevel
{
public:
    std::vector<GameObject> Blocs;
    GameLevel() {}
    // loads level from file
    void Load(const char *file, unsigned int levelWidth, unsigned int levelHeight);
    // render level
    void Draw(SpriteRenderer &renderer, OrthographicCamera &camera);
    // check if the level is completed (all non-solid tiles are destroyed)
    bool IsCompleted();

private:
    // initialize level from tile data
    void Init(std::vector<Bloc> tileData, unsigned int levelWidth, unsigned int levelHeight);
};

#endif