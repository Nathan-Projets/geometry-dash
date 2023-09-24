#include "game_level.hpp"

GameLevel::~GameLevel()
{
}

void GameLevel::Load(const char *file, unsigned int levelWidth, unsigned int levelHeight)
{
    this->Blocs.clear();

    std::vector<Bloc> tileData;

    xml_document<> doc;
    xml_node<> *root_node = NULL;

    std::ifstream levelFile(file);
    std::vector<char> buffer((std::istreambuf_iterator<char>(levelFile)), std::istreambuf_iterator<char>());
    buffer.push_back('\0');

    doc.parse<0>(&buffer[0]);

    root_node = doc.first_node("Level");

    for (xml_node<> *tile_node = root_node->first_node("Tile"); tile_node; tile_node = tile_node->next_sibling())
    {
        int tileCode = atoi(tile_node->first_attribute("id")->value());
        auto x = atof(tile_node->first_attribute("x")->value());
        auto y = atof(tile_node->first_attribute("y")->value());
        std::string textureID = TILESET.at((TileCode)tileCode).TextureID;
        bool solid = TILESET.at((TileCode)tileCode).Solid;

        Bloc bloc;
        bloc.x = x;
        bloc.y = y;
        bloc.tile = TILESET.at((TileCode)tileCode);
        bloc.type = (TileCode)tileCode;

        if (bloc.x > Max.x)
            Max.x = bloc.x;
        if (bloc.y > Max.y)
            Max.y = bloc.y;

        tileData.push_back(bloc);
    }

    if (tileData.size() > 0)
    {
        this->Init(tileData, levelWidth, levelHeight);
    }
}

void GameLevel::Init(std::vector<Bloc> tileData, unsigned int levelWidth, unsigned int levelHeight)
{
    this->Win = false;
    float unit_width = SCREEN_WIDTH / SPRITE_PER_WIDTH;
    float unit_height = SCREEN_HEIGHT / SPRITE_PER_HEIGHT;

    for (const Bloc &bloc : tileData)
    {
        glm::vec3 color(0.49f, 0.49f, 1.0f);
        glm::vec2 pos(unit_width * (bloc.x), unit_height * (SPRITE_PER_HEIGHT - bloc.y));
        glm::vec2 size(unit_width, unit_height);

        GameObstacle obj(pos, size, glm::vec2(0.0f), ResourceManager::GetTexture(bloc.tile.TextureID), bloc.type);
        obj.Color = color;
        if (bloc.type == TileCode::WINAREA)
        {
            obj.Color = glm::vec3(0.631f, 1.0f, 0.784f);
        }
        obj.setSolid(bloc.tile.Solid);
        obj.setDangerous(bloc.tile.Dangerous);
        this->Blocs.push_back(obj);
    }
}

void GameLevel::Draw(SpriteRenderer &renderer, OrthographicCamera &camera)
{
    for (GameObject &tile : this->Blocs)
    {
        tile.Draw(renderer, camera);
    }
}