#include "game_level.hpp"

GameLevel::GameLevel() : Win(false), Pause(false), Max(glm::vec2(0.0f)), Filepath(std::string("")), LastSave(0), EndLevel(0)
{
}

GameLevel::~GameLevel()
{
}

void GameLevel::Save(unsigned int levelWidth, unsigned int levelHeight)
{
    this->LastSave = this->Tiles.size();

    xml_document<> doc;
    xml_node<> *root_node = doc.allocate_node(node_element, "Level");
    doc.append_node(root_node);

    for (auto &tile : this->Tiles)
    {
        xml_node<> *child = doc.allocate_node(node_element, "Tile");

        int objX = static_cast<int>(tile.second->Position.x / SPRITE_WIDTH);
        int objY = static_cast<int>(tile.second->Position.y / SPRITE_HEIGHT);

        if (objX > this->Max.x)
        {
            this->Max.x = objX;
        }

        child->append_attribute(doc.allocate_attribute("id", doc.allocate_string(std::to_string(tile.second->getType()).data())));
        child->append_attribute(doc.allocate_attribute("x", doc.allocate_string(std::to_string(objX).c_str())));
        child->append_attribute(doc.allocate_attribute("y", doc.allocate_string(std::to_string(objY).c_str())));

        root_node->append_node(child);
    }

    std::string xml_as_string;
    print(std::back_inserter(xml_as_string), doc, 0);

    std::ofstream file_stored(this->Filepath);
    file_stored << doc;
    file_stored.close();
    doc.clear();

    std::cout << "Level saved to " << this->Filepath << std::endl;
}

void GameLevel::Delete()
{
    std::remove(this->Filepath.c_str());
}

void GameLevel::Reset()
{
    this->Pause = false;
    this->Win = false;
    for (auto &tile : this->Tiles)
    {
        tile.second->Reset();
    }
}

void GameLevel::Load(char *file, unsigned int levelWidth, unsigned int levelHeight)
{
    this->Tiles.clear();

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

        this->Max.x = -1;
        this->Max.y = -1;

        if (bloc.x > this->Max.x)
            this->Max.x = bloc.x;
        if (bloc.y > this->Max.y)
            this->Max.y = bloc.y;

        tileData.push_back(bloc);
    }

    this->Filepath = std::string(file);
    this->Init(tileData, levelWidth, levelHeight);
}

void GameLevel::Init(std::vector<Bloc> tileData, unsigned int levelWidth, unsigned int levelHeight)
{
    this->Win = false;

    for (const Bloc &bloc : tileData)
    {
        glm::vec3 color(1.0f);
        glm::vec2 pos(bloc.x * SPRITE_WIDTH, bloc.y * SPRITE_HEIGHT);
        glm::vec2 size(SPRITE_WIDTH, SPRITE_HEIGHT);

        GameObstacle obj(pos, size, glm::vec2(0.0f), ResourceManager::GetTexture(bloc.tile.TextureID), bloc.type);
        obj.Color = color;
        obj.setSolid(bloc.tile.Solid);
        obj.setDangerous(bloc.tile.Dangerous);

        std::shared_ptr<GameObstacle> gameObj = std::make_shared<GameObstacle>(obj);
        this->Tiles[std::make_pair(int(std::ceil(bloc.x)), int(std::ceil(bloc.y)))] = gameObj;
    }

    this->AddGroundTiles(levelWidth, levelHeight);
}

void GameLevel::AddGroundTiles(int levelWidth, int levelHeight)
{
    int numberTiles = this->Max.x;
    float sizeLevel = numberTiles * SPRITE_WIDTH;
    if (sizeLevel < levelWidth)
    {
        sizeLevel = levelWidth;
        numberTiles = SPRITE_PER_WIDTH;
    }

    float y = SPRITE_HEIGHT * SPRITE_PER_HEIGHT;

    for (float i = -6.0f; i <= numberTiles + 6; i += 1.0f)
    {
        GameObstacle obj(glm::vec2(i * SPRITE_WIDTH, y), glm::vec2(SPRITE_WIDTH, SPRITE_HEIGHT), glm::vec2(0.0f), ResourceManager::GetTexture("ground"), TileCode::FLOOR);
        obj.setSolid(true);
        obj.setVisible(false);

        std::shared_ptr<GameObstacle> gameObj = std::make_shared<GameObstacle>(obj);
        this->Grounds[std::make_pair(i, SPRITE_PER_HEIGHT)] = gameObj;
    }

    GameObstacle obj(glm::vec2((numberTiles + 6) * SPRITE_WIDTH, y / 2), glm::vec2(SPRITE_WIDTH, SPRITE_HEIGHT), glm::vec2(0.0f), ResourceManager::GetTexture("ground"), TileCode::FLOOR);
    obj.setSolid(true);
    obj.setVisible(false);
    std::shared_ptr<GameObstacle> gameObj = std::make_shared<GameObstacle>(obj);
    this->EndLevel = gameObj;
}

void GameLevel::Draw(SpriteRenderer &renderer, OrthographicCamera &camera)
{
    for (auto &tile : this->Tiles)
    {
        tile.second->Draw(renderer, camera);
    }

    int numberTiles = this->Max.x;
    float sizeLevel = numberTiles * SPRITE_WIDTH;
    if (sizeLevel < SCREEN_WIDTH)
    {
        sizeLevel = SCREEN_WIDTH;
        numberTiles = SPRITE_PER_WIDTH;
    }

    for (float i = -6.0f; i <= numberTiles + 6; i += 3.0f)
    {
        renderer.DrawSprite(camera, ResourceManager::GetTexture("ground"), glm::vec2(i * SPRITE_WIDTH, SPRITE_HEIGHT * SPRITE_PER_HEIGHT), glm::vec2(SPRITE_WIDTH * 3, SPRITE_HEIGHT * 3), 0.0f, glm::vec3(0.0f, 0.41f, 0.84f));
    }
}