#ifndef UI_ELEMENT_HPP
#define UI_ELEMENT_HPP

#include "sprite_renderer.hpp"

class UIElement
{
public:
    virtual void Render(OrthographicCamera &camera) = 0;
    virtual glm::vec2 getPosition() const { return this->Position; }
    virtual glm::vec2 getSize() const { return this->Size; }
    virtual glm::vec3 getColor() const { return this->Color; }
    virtual bool getVisible() const { return this->Visible; }

    virtual void setPosition(glm::vec2 pos) { this->Position = pos; }
    virtual void setSize(glm::vec2 size) { this->Size = size; }
    virtual void setColor(glm::vec3 color) { this->Color = color; }
    virtual void setVisible(bool visible) { this->Visible = visible; }

protected:
    glm::vec2 Position;
    glm::vec2 Size;
    glm::vec3 Color;
    bool Visible;
};

#endif