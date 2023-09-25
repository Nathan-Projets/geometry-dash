#ifndef UI_BUTTON_HPP
#define UI_BUTTON_HPP

#include <iostream>
#include <functional>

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
    virtual void setPosition(glm::vec2 position) override
    {
        this->Position = position;
        this->Text->setPosition(this->Position + this->Margin + this->Padding);
    }
    void setText(UIText *text) { this->Text = text; }
    UIText *getText() const { return this->Text; }
    void setMargin(glm::vec2 margin)
    {
        this->Margin = margin;
        this->Text->setPosition(this->Position + this->Margin + this->Padding);
    }
    void setPadding(glm::vec2 padding)
    {
        this->Padding = padding;
        this->Text->setPosition(this->Position + this->Margin + this->Padding);
    }

    void AddHandlerClick(std::function<void()> func) { this->handlerClick = func; }
    void HandleClick() { this->handlerClick(); }

    virtual void Render() override;

private:
    float Rotate;

    glm::vec2 Margin;
    glm::vec2 Padding;

    Texture2D *Texture;
    UIText *Text;

    Shader shader;
    unsigned int VAO;

    std::function<void()> handlerClick;

    void Init();
};

#endif