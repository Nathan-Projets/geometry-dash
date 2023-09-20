#ifndef ENV_HPP
#define ENV_HPP

#include <iostream>
#include <map>

const std::string WINDOW_NAME = "Geometry Dash";
const unsigned int SCREEN_WIDTH = 1200;
const unsigned int SCREEN_HEIGHT = 600;
const unsigned int SPRITE_PER_WIDTH = 20;
const unsigned int SPRITE_PER_HEIGHT = 10;


enum TileCode
{
    FLOOR = 0,
    CUBE1 = 1
};

const std::map<TileCode, std::string> TILESET {
    {TileCode::FLOOR, "ground"},
    {TileCode::CUBE1, "cube1"}
};

#endif