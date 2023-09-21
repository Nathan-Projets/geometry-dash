#include "game_level.hpp"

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
        std::string textureID = TILESET.at((TileCode)tileCode);

        Bloc tile;
        tile.x = x;
        tile.y = y;
        tile.textureID = textureID;

        tileData.push_back(tile);
    }

    if (tileData.size() > 0)
    {
        this->Init(tileData, levelWidth, levelHeight);
    }
}

void GameLevel::Init(std::vector<Bloc> tileData, unsigned int levelWidth, unsigned int levelHeight)
{
    float unit_width = SCREEN_WIDTH / SPRITE_PER_WIDTH;
    float unit_height = SCREEN_HEIGHT / SPRITE_PER_HEIGHT;

    for (const Bloc &bloc : tileData)
    {
        glm::vec3 color(1.0f);
        glm::vec2 pos(unit_width * (bloc.x), unit_height * (SPRITE_PER_HEIGHT - bloc.y));
        glm::vec2 size(unit_width, unit_height);
        GameObject obj(pos, size, ResourceManager::GetTexture(bloc.textureID), glm::vec3(0.49f, 0.49f, 1.0f));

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