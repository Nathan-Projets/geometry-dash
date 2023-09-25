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
    virtual void setPosition(glm::vec2 position) override { this->Position.x = position.x; this->Position.y = position.y; }
    void setPosition(float x, float y) { this->Position.x = x; this->Position.y = y; }
    void setContent(std::string content) { this->Content = content; this->Size = this->Renderer->computeSizeText(this->Content, this->Scale); }

    std::string getContent() const { return this->Content; }
    glm::vec3 getInitialColor() const { return this->InitialColor; }
    float getScale() const { return this->Scale; }
    TextRenderer * getRenderer() const { return this->Renderer; }

    virtual void Render() override;

private:
    
    std::string Content;
    float Scale;
    glm::vec3 InitialColor;

    Shader Shader;
    TextRenderer *Renderer;

    unsigned int VAO, VBO;

    void Init();
};

#endif