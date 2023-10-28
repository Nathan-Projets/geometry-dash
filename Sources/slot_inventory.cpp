#include "slot_inventory.hpp"

Slot::Slot(glm::vec2 position, glm::vec2 size, int itemID)
{
    this->EmptySlot = new UIButton(position, size);
    this->EmptySlot->setColor(glm::vec3(1.0f));
    this->EmptySlot->setTexture(new Texture2D(ResourceManager::GetTexture("slot")));
    this->EmptySlot->setShader(ResourceManager::GetShader("sprite"));
    this->Item = nullptr;
    this->ItemID = itemID;
    this->Renderer = nullptr;
    this->Selected = false;
}

Slot::~Slot()
{
}

void Slot::SetItem(SpriteRenderer *renderer, Texture2D *item)
{
    this->Item = item;
    this->Renderer = renderer;
}

void Slot::Render(OrthographicCamera &camera)
{
    this->EmptySlot->setColor(this->Selected ? glm::vec3(1.0f) : glm::vec3(0.5f));
    this->EmptySlot->Render(camera);
    if (this->Item && this->Renderer)
    {
        glm::vec2 pos = this->EmptySlot->getPosition();
        glm::vec2 size = this->EmptySlot->getSize();
        float padding = 10.0f;
        this->Renderer->DrawSprite(camera, *(this->Item), pos + padding, size - padding * 2, 0.0f, this->Selected ? glm::vec3(1.0f) : glm::vec3(0.5f));
    }
}

void Slot::AddHandlerClick(std::function<void()> func)
{
    this->EmptySlot->AddHandlerClick(func);
}

void Slot::HandleClick()
{
    this->EmptySlot->HandleClick();
}
