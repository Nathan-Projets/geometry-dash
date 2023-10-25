#ifndef ENV_HPP
#define ENV_HPP

#include <iostream>
#include <map>

const std::string WINDOW_NAME = "Geometry Dash";

const unsigned int SCREEN_WIDTH = 1280;
const unsigned int SCREEN_HEIGHT = 720;

const unsigned int SPRITE_WIDTH = 32;
const unsigned int SPRITE_HEIGHT = 32;

const unsigned int SPRITE_PER_WIDTH = SCREEN_WIDTH / SPRITE_WIDTH;
const unsigned int SPRITE_PER_HEIGHT = SCREEN_HEIGHT / SPRITE_HEIGHT;

const unsigned int FPS_144 = 144;
const unsigned int FPS_60 = 60;
const unsigned int FPS_30 = 30;
const unsigned int FPS_CAP = FPS_144;

enum TileCode
{
    NOTHING = -1,
    FLOOR = 0,
    SPIKE = 1,
    WINAREA = 2,
    CIRCLE = 3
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
    {TileCode::WINAREA, {"winarea", false, false}},
    {TileCode::CIRCLE, {"circle", false, false}}
};

#endif