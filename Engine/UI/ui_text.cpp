#include "ui_text.hpp"

UIText::UIText(std::string content, float scale, TextRenderer *renderer, glm::vec3 color) : Content(content), Scale(scale), ScaleHover(scale * 1.05f), Renderer(renderer)
{
    this->Position = glm::vec2(0.0f);
    this->Size = renderer->computeSizeText(content, scale);
    this->Color = color;
    this->InitialColor = color;
    this->Hover = false;
    this->Visible = true;
    Init();
}

UIText::~UIText()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
}

void UIText::Init()
{
    // load and configure shader
    this->Shader = ResourceManager::LoadShader("Resources/Shaders/text_2d.vs", "Resources/Shaders/text_2d.frag", nullptr, "text");

    this->Shader.SetMatrix4("projection", this->Renderer->getProjection(), true);
    this->Shader.SetInteger("text", 0);
    // configure VAO/VBO for texture quads
    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);
    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void UIText::Render(OrthographicCamera &camera)
{
    if (!this->Visible)
        return;

    std::map<char, Character> chars = this->Renderer->getCharacters();

    this->Shader.Use();
    this->Shader.SetVector3f("textColor", this->Color);
    this->Shader.SetMatrix4("projection", camera.GetViewProjectionMatrix());

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(this->VAO);

    float x = this->Position.x;
    float sizeScale = this->Hover ? this->ScaleHover : this->Scale;

    // iterate through all characters
    std::string::const_iterator c;
    for (c = this->Content.begin(); c != this->Content.end(); c++)
    {
        Character ch = chars[*c];

        float xpos = x + ch.Bearing.x * sizeScale;
        float ypos = this->Position.y + (chars['H'].Bearing.y - ch.Bearing.y) * sizeScale;

        float w = ch.Size.x * sizeScale;
        float h = ch.Size.y * sizeScale;

        float vertices[6][4] = {
            {xpos, ypos + h, 0.0f, 1.0f},
            {xpos + w, ypos, 1.0f, 0.0f},
            {xpos, ypos, 0.0f, 0.0f},

            {xpos, ypos + h, 0.0f, 1.0f},
            {xpos + w, ypos + h, 1.0f, 1.0f},
            {xpos + w, ypos, 1.0f, 0.0f}};
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glDrawArrays(GL_TRIANGLES, 0, 6);

        int shift = (ch.Advance >> 6) * sizeScale;
        x += shift;
    }

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}