#ifndef UI_TEXT_HPP
#define UI_TEXT_HPP

#include <iostream>

#include "ui_element.hpp"
#include "text_renderer.hpp"

class UIText : public UIElement
{
public:
    UIText(std::string content, float scale, TextRenderer *renderer, glm::vec3 color = glm::vec3(1.0f));
    ~UIText();

    void setShader(Shader &shader) { this->Shader = shader; }
    void setRenderer(TextRenderer *renderer) { this->Renderer = renderer; }
    virtual void setPosition(glm::vec2 position) override
    {
        this->Position.x = position.x;
        this->Position.y = position.y;
    }
    void setPosition(float x, float y)
    {
        this->Position.x = x;
        this->Position.y = y;
    }
    void setContent(std::string content)
    {
        this->Content = content;
        this->Size = this->Renderer->computeSizeText(this->Content, this->Scale);
    }
    void setScale(float scale)
    {
        this->Scale = scale;
        this->ScaleHover = scale * 1.05f;
        this->updateSize();
    }
    void updateSize()
    {
        if (this->Hover)
            this->Size = this->Renderer->computeSizeText(this->Content, this->ScaleHover);
        else
            this->Size = this->Renderer->computeSizeText(this->Content, this->Scale);
    }

    bool isHover() const { return this->Hover; }
    void setHover(bool isHover) { this->Hover = isHover; }

    std::string getContent() const { return this->Content; }
    glm::vec3 getInitialColor() const { return this->InitialColor; }
    float getScale() const { return this->Scale; }
    float getScaleHover() const { return this->ScaleHover; }
    TextRenderer *getRenderer() const { return this->Renderer; }

    virtual void Render(OrthographicCamera& camera) override;

private:
    std::string Content;
    float Scale, ScaleHover;
    glm::vec3 InitialColor;
    bool Hover;

    Shader Shader;
    TextRenderer *Renderer;

    unsigned int VAO, VBO;

    void Init();
};

#endif