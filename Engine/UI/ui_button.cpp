#include "ui_button.hpp"

UIButton::UIButton(glm::vec2 pos, glm::vec2 size, Texture2D *sprite, float rotate, glm::vec3 color) : Rotate(rotate), Margin(glm::vec2(0.0f)), Padding(glm::vec2(5.0f)), Texture(sprite), Text(nullptr)
{
    this->Position = pos;
    this->Size = size;
    this->Color = color;
    Init();
}

UIButton::UIButton(glm::vec2 pos, glm::vec2 size, Texture2D *sprite, UIText *text, float rotate, glm::vec3 color) : Rotate(rotate), Margin(glm::vec2(0.0f)), Padding(glm::vec2(5.0f)), Texture(sprite), Text(text)
{
    this->Position = pos;
    this->Size = size;
    this->Color = color;
    Init();
}

UIButton::UIButton(glm::vec2 pos, glm::vec2 size, UIText *text) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(5.0f)), Texture(nullptr), Text(text)
{
    this->Position = pos;
    this->Size = size;
    this->Color = glm::vec3(-1.0f);
    Init();
}

UIButton::UIButton(glm::vec2 pos, glm::vec2 size) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(5.0f)), Texture(nullptr), Text(nullptr)
{
    this->Position = pos;
    this->Size = size;
    this->Color = glm::vec3(-1.0f);
    Init();
}

UIButton::UIButton(glm::vec2 pos, UIText *text) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(5.0f)), Texture(nullptr), Text(text)
{
    this->Position = pos;
    this->Size = glm::vec2(0.0f);
    this->Color = glm::vec3(-1.0f);
    Init();
}

UIButton::UIButton(UIText *text) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(5.0f)), Texture(nullptr), Text(text)
{
    this->Position = glm::vec2(0.0f);
    this->Size = glm::vec2(0.0f);
    this->Color = glm::vec3(-1.0f);
    Init();
}

UIButton::~UIButton()
{
    glDeleteVertexArrays(1, &this->VAO);
    delete this->Texture;
    delete this->Text;
}

void UIButton::Init()
{
    // change origin of text
    this->Text->setPosition(this->Position + this->Margin + this->Padding);
    this->Size = this->Text->getSize();

    // configure VAO/VBO
    unsigned int VBO;
    float vertices[] = {
        // pos      // tex
        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f,

        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f};

    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindVertexArray(this->VAO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void UIButton::Render()
{
    this->shader.Use();
    glm::mat4 model = glm::mat4(1.0f);

    // Use this->Text->getContent() to get the text size and define the background
    this->Size = this->Text->getSize();

    model = glm::translate(model, glm::vec3(this->Position, 0.0f)); // first translate (transformations are: scale happens first, then rotation, and then final translation happens; reversed order)

    model = glm::translate(model, glm::vec3(0.5f * this->Size.x, 0.5f * this->Size.y, 0.0f));   // move origin of rotation to center of quad
    model = glm::rotate(model, glm::radians(this->Rotate), glm::vec3(0.0f, 0.0f, 1.0f));        // then rotate
    model = glm::translate(model, glm::vec3(-0.5f * this->Size.x, -0.5f * this->Size.y, 0.0f)); // move origin back

    model = glm::scale(model, glm::vec3(this->Size + (this->Padding * 2.0f), 1.0f)); // last scale

    this->shader.SetMatrix4("model", model);

    if (this->Color == glm::vec3(-1.0f))
    {
        this->shader.SetInteger("useBGColor", 0);
    }
    else
    {
        this->shader.SetInteger("useBGColor", 1);
    }

    this->shader.SetVector3f("spriteColor", this->Color);

    glBindVertexArray(this->VAO);

    if (this->Texture)
    {
        this->shader.SetInteger("textureToggle", 1);
        glActiveTexture(GL_TEXTURE0);
        this->Texture->Bind();
    }
    else
    {
        this->shader.SetInteger("textureToggle", 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    if (this->Text)
    {
        this->Text->Render();
    }
}