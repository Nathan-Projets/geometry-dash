#ifndef UI_TEXT_HPP
#define UI_TEXT_HPP

#include <iostream>

#include "ui_element.hpp"
#include "text_renderer.hpp"

class UIText : public UIElement
{
public:
    UIText(std::string content, float scale, glm::vec3 color = glm::vec3(1.0f));
    UIText(std::string content, float scale, TextRenderer *renderer, glm::vec3 color = glm::vec3(1.0f));
    ~UIText();

    void setShader(Shader &shader) { this->Shader = shader; }
    void setRenderer(TextRenderer *renderer) { this->Renderer = renderer; }
    void setPosition(glm::vec2 position) { this->Position.x = position.x; this->Position.y = position.y; }
    void setPosition(float x, float y) { this->Position.x = x; this->Position.y = y; }
    void setColor(glm::vec3 color) { this->Color = color; }
    void setContent(std::string content) { this->Content = content; }

    std::string getContent() const { return this->Content; }
    float getScale() const { return this->Scale; }
    glm::vec2 getPosition() const { return this->Position; }
    TextRenderer * getRenderer() const { return this->Renderer; }

    virtual void Render() override;

private:
    glm::vec2 Position;
    std::string Content;
    glm::vec3 Color;
    float Scale;

    Shader Shader;
    TextRenderer *Renderer;

    unsigned int VAO, VBO;

    void Init();
};

#endif