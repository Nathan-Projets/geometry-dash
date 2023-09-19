#ifndef UI_BUTTON_HPP
#define UI_BUTTON_HPP

#include <iostream>

#include "ui_element.hpp"
#include "ui_text.hpp"
#include "texture.hpp"

class UIButton : public UIElement
{
public:
    UIButton(glm::vec2 pos, glm::vec2 size, Texture2D *sprite, float rotate = 0.0f, glm::vec3 color = glm::vec3(-1.0f));
    UIButton(glm::vec2 pos, glm::vec2 size, Texture2D *sprite, UIText *text, float rotate = 0.0f, glm::vec3 color = glm::vec3(-1.0f));
    UIButton(glm::vec2 pos, glm::vec2 size, UIText *text);
    UIButton(glm::vec2 pos, glm::vec2 size);
    UIButton(glm::vec2 pos, UIText *text);
    UIButton(UIText *text);
    ~UIButton();

    void setShader(Shader &shader) { this->shader = shader; }
    void setColor(glm::vec3 color) { this->Color = color; }
    void setPosition(glm::vec2 position) { this->Position = position; this->Text->setPosition(this->Position + this->Margin + this->Padding); }
    void setText(UIText *text) { this->Text = text; }
    void setMargin(glm::vec2 margin) {
        this->Margin = margin;
        this->Text->setPosition(this->Position + this->Margin + this->Padding);
    }
    void setPadding(glm::vec2 padding) {
        this->Padding = padding;        
        this->Text->setPosition(this->Position + this->Margin + this->Padding);
    }

    glm::vec2 getPosition() const { return this->Position; }
    glm::vec2 getSize() const { return this->Size; }

    virtual void Render() override;

private:
    glm::vec2 Position;
    glm::vec2 Size;
    float Rotate;
    glm::vec3 Color;

    glm::vec2 Margin;
    glm::vec2 Padding;

    Texture2D *Texture;
    UIText *Text;

    Shader shader;
    unsigned int VAO;

    void Init();
};

#endif