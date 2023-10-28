#ifndef SLOT_INVENTORY_HPP
#define SLOT_INVENTORY_HPP

#include <functional>

#include "orthographic_camera.hpp"
#include "resource_manager.hpp"
#include "sprite_renderer.hpp"
#include "ui_button.hpp"

class Slot
{
private:
    bool Selected;

public:
    SpriteRenderer *Renderer;
    UIButton *EmptySlot;
    Texture2D *Item;
    int ItemID;

public:
    Slot(glm::vec2 position, glm::vec2 size, int itemID);
    ~Slot();

    void SetItem(SpriteRenderer *renderer, Texture2D *item);
    void Render(OrthographicCamera &camera);
    void AddHandlerClick(std::function<void()> func);
    void HandleClick();

    glm::vec2 GetPosition() const { return this->EmptySlot->getPosition(); }
    glm::vec2 GetSize() const { return this->EmptySlot->getSize(); }
    void SetSelected(bool selected) { this->Selected = selected; }
    bool GetSelected() const { return this->Selected; }
};

#endif