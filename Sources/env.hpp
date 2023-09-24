#ifndef ENV_HPP
#define ENV_HPP

#include <iostream>
#include <map>

const std::string WINDOW_NAME = "Geometry Dash";
const unsigned int SCREEN_WIDTH = 1200;
const unsigned int SCREEN_HEIGHT = 675;
const unsigned int SPRITE_PER_WIDTH = 20;
const unsigned int SPRITE_PER_HEIGHT = 10;
const unsigned int FPS_144 = 144;
const unsigned int FPS_60 = 60;
const unsigned int FPS_30 = 30;
const unsigned int FPS_CAP = FPS_144;

enum TileCode
{
    FLOOR = 0,
    SPIKE = 1,
    WINAREA = 2
};

struct Tile
{
    std::string TextureID;
    bool Solid;
    bool Dangerous;
};

const std::map<TileCode, Tile> TILESET
{
    {TileCode::FLOOR, {"ground", true, false}},
    {TileCode::SPIKE, {"spike", false, true}},
    {TileCode::WINAREA, {"winarea", false, false}}
};

#endif