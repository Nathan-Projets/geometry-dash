#ifndef GAME_LEVEL_HPP
#define GAME_LEVEL_HPP

#include "env.hpp"

#include <map>
#include <vector>
#include <fstream>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "rapidxml.hpp"
using namespace rapidxml;

#include "game_object.hpp"
#include "game_obstacle.hpp"
#include "sprite_renderer.hpp"
#include "resource_manager.hpp"

struct Bloc
{
    float x, y;
    Tile tile;
    TileCode type;
};

class GameLevel
{
public:
    std::map<std::pair<int, int>, std::shared_ptr<GameObstacle>> Tiles;

    bool Win;
    glm::vec2 Max;

    GameLevel() : Max(glm::vec2(0.0f)) {}
    ~GameLevel();
    // loads level from file
    void Load(const char *file, unsigned int levelWidth, unsigned int levelHeight);
    // render level
    void Draw(SpriteRenderer &renderer, OrthographicCamera &camera);

    bool IsCompleted() const { return this->Win; }

private:
    // initialize level from tile data
    void Init(std::vector<Bloc> tileData, unsigned int levelWidth, unsigned int levelHeight);
};

#endif