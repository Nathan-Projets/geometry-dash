#include "ui_button.hpp"

UIButton::UIButton(glm::vec2 pos, glm::vec2 size, Texture2D *sprite, float rotate, glm::vec3 color) : Rotate(rotate), Margin(glm::vec2(0.0f)), Padding(glm::vec2(0.0f)), Texture(sprite), Text(nullptr)
{
    this->Position = pos;
    this->Size = size;
    this->InitialSize = size;
    this->Color = color;
    this->Hover = false;
    this->Visible = true;
    Init();
}

UIButton::UIButton(glm::vec2 pos, glm::vec2 size, Texture2D *sprite, UIText *text, float rotate, glm::vec3 color) : Rotate(rotate), Margin(glm::vec2(0.0f)), Padding(glm::vec2(0.0f)), Texture(sprite), Text(text)
{
    this->Position = pos;
    this->Size = size;
    this->InitialSize = size;
    this->Color = color;
    this->Hover = false;
    this->Visible = true;
    Init();
}

UIButton::UIButton(glm::vec2 pos, glm::vec2 size, UIText *text) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(0.0f)), Texture(nullptr), Text(text)
{
    this->Position = pos;
    this->Size = size;
    this->InitialSize = size;
    this->Color = glm::vec3(-1.0f);
    this->Hover = false;
    this->Visible = true;
    Init();
}

UIButton::UIButton(glm::vec2 pos, glm::vec2 size) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(0.0f)), Texture(nullptr), Text(nullptr)
{
    this->Position = pos;
    this->Size = size;
    this->InitialSize = size;
    this->Color = glm::vec3(-1.0f);
    this->Hover = false;
    this->Visible = true;
    Init();
}

UIButton::UIButton(glm::vec2 pos, UIText *text) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(0.0f)), Texture(nullptr), Text(text)
{
    this->Position = pos;
    this->Size = this->Text->getSize();
    this->InitialSize = this->Size;
    this->Color = glm::vec3(-1.0f);
    this->Hover = false;
    this->Visible = true;
    Init();
}

UIButton::UIButton(UIText *text) : Rotate(0.0f), Margin(glm::vec2(0.0f)), Padding(glm::vec2(0.0f)), Texture(nullptr), Text(text)
{
    this->Position = glm::vec2(0.0f);
    this->Size = this->Text->getSize();
    this->InitialSize = this->Size;
    this->Color = glm::vec3(-1.0f);
    this->Hover = false;
    this->Visible = true;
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
    if (this->Text)
    {
        this->Text->setPosition(this->Position);
        this->Text->updateSize();
        this->Size = this->Text->getSize();
        this->InitialSize = this->Size;
    }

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

void UIButton::Render(OrthographicCamera &camera)
{
    if (!this->Visible)
        return;

    this->shader.Use();
    glm::mat4 model = glm::mat4(1.0f);

    this->shader.SetMatrix4("projection", camera.GetViewProjectionMatrix());

    if (this->Text)
    {
        this->Text->setHover(this->Hover);
        this->Text->updateSize();
        this->Size = this->Text->getSize();
    }

    glm::vec2 hoverSize(this->InitialSize * 1.05f);

    this->Size = this->Hover ? glm::mix(this->Size, hoverSize, 0.5f) : glm::mix(this->Size, this->InitialSize, 0.5f);

    glm::vec2 delta((this->Size - this->InitialSize) * 0.5f);

    if (this->Text)
        this->Text->setPosition(this->Position - delta);

    model = glm::translate(model, glm::vec3(this->Position - this->Padding - delta, 0.0f));

    model = glm::translate(model, glm::vec3(0.5f * this->Size.x, 0.5f * this->Size.y, 0.0f));
    model = glm::rotate(model, glm::radians(this->Rotate), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::translate(model, glm::vec3(-0.5f * this->Size.x, -0.5f * this->Size.y, 0.0f));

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
        this->Text->Render(camera);
    }
}