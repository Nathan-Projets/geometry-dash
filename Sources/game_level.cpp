#include "game_level.hpp"

void GameLevel::Load(const char *file, unsigned int levelWidth, unsigned int levelHeight)
{
    this->Blocs.clear();

    std::vector<std::vector<Bloc>> tileData;

    xml_document<> doc;
    xml_node<> *root_node = NULL;

    std::ifstream levelFile(file);
    std::vector<char> buffer((std::istreambuf_iterator<char>(levelFile)), std::istreambuf_iterator<char>());
    buffer.push_back('\0');

    doc.parse<0>(&buffer[0]);

    root_node = doc.first_node("Level");

    for (xml_node<> *row_node = root_node->first_node("Row"); row_node; row_node = row_node->next_sibling())
    {
        std::vector<Bloc> row;

        auto y = atoi(row_node->first_attribute("y")->value());

        for (xml_node<> *tile_node = row_node->first_node("Tile"); tile_node; tile_node = tile_node->next_sibling())
        {
            int tileCode = atoi(tile_node->first_attribute("id")->value());
            auto x = atoi(tile_node->first_attribute("x")->value());
            std::string textureID = TILESET.at((TileCode)tileCode);

            Bloc tile;
            tile.x = x;
            tile.y = y;
            tile.textureID = textureID;

            row.push_back(tile);
        }
        tileData.push_back(row);
    }

    if (tileData.size() > 0)
    {
        this->Init(tileData, levelWidth, levelHeight);
    }
}

void GameLevel::Init(std::vector<std::vector<Bloc>> tileData, unsigned int levelWidth, unsigned int levelHeight)
{
    float unit_width = SCREEN_WIDTH / SPRITE_PER_WIDTH;
    float unit_height = SCREEN_HEIGHT / SPRITE_PER_HEIGHT;

    for (const auto &row : tileData)
    {
        for (const Bloc &bloc : row)
        {
            int newY = SPRITE_PER_HEIGHT - 1 - bloc.y;
            glm::vec3 color(1.0f);
            glm::vec2 pos(unit_width * (bloc.x), unit_height * newY);
            glm::vec2 size(unit_width, unit_height);
            GameObject obj(pos, size, ResourceManager::GetTexture(bloc.textureID), glm::vec3(0.0f, 1.0f, 0.004f));
            GameObject obj2;
            GameObject obj3;

            if (bloc.textureID.compare("ground") == 0)
            {
                obj.Color = glm::vec3(0.49f, 0.49f, 1.0f);
            }
            else
            {
                obj2 = GameObject(pos, size, ResourceManager::GetTexture(bloc.textureID + ".2"), glm::vec3(0.0f, 1.0f, 1.0f));
                obj3 = GameObject(pos, size, ResourceManager::GetTexture(bloc.textureID + ".3"), glm::vec3(0.0f));
            }

            this->Blocs.push_back(obj);
            this->Blocs.push_back(obj2);
            this->Blocs.push_back(obj3);
        }
    }
}

void GameLevel::Draw(SpriteRenderer &renderer)
{
    for (GameObject &tile : this->Blocs)
    {
        tile.Draw(renderer);
    }
}