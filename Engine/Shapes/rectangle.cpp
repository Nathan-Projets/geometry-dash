#include "rectangle.hpp"

Rect::Rect(Shader &shader) : Size(glm::vec2(10.0f)), Position(glm::vec2(0.0f)), Color(glm::vec3(1.0f)), Rotation(0.0f), Border(0.0f)
{
    this->shader = shader;
    this->initRenderData();
}

Rect::~Rect()
{
    glDeleteVertexArrays(1, &this->VAO);
}

void Rect::Draw(OrthographicCamera &camera)
{
    this->shader.Use();
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(this->Position, 0.0f)); // first translate (transformations are: scale happens first, then rotation, and then final translation happens; reversed order)

    model = glm::translate(model, glm::vec3(0.5f * this->Size.x, 0.5f * this->Size.y, 0.0f));   // move origin of rotation to center of quad
    model = glm::rotate(model, glm::radians(this->Rotation), glm::vec3(0.0f, 0.0f, 1.0f));      // then rotate
    model = glm::translate(model, glm::vec3(-0.5f * this->Size.x, -0.5f * this->Size.y, 0.0f)); // move origin back

    model = glm::scale(model, glm::vec3(this->Size, 1.0f)); // last scale

    this->shader.SetMatrix4("model", model);
    this->shader.SetMatrix4("projection", camera.GetViewProjectionMatrix());
    this->shader.SetVector3f("spriteColor", this->Color);

    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLES, 0, this->Vertices.size() / 2);
    glBindVertexArray(0);
}

void Rect::initRenderData()
{
    unsigned int VBO;

    // Generate Rounded corner vertices

    int numberTriangles = 3; // number of triangles per quart
    float angleStep = (M_PI / 2.0f) / numberTriangles;
    float radius = 1.0f;
    glm::vec2 center(0.5f);

    float width = 0.75f * radius;
    float widthBorder = (radius - width) / 2.0f;

    float height = 0.75f * radius;
    float heightBorder = (radius - height) / 2.0f;

    for (int j = 0; j < numberTriangles; j++) // Bottom Right Quart
    {
        float angle = angleStep * (0 * numberTriangles + j);
        float anglen1 = angleStep * ((0 * numberTriangles + j) + 1);

        float newX = (widthBorder * std::cos(angle)) + center.x + (width / 2.0f);
        float newY = (heightBorder * std::sin(angle)) + center.y + (height / 2.0f);

        float newX1 = (widthBorder * std::cos(anglen1)) + center.x + (width / 2.0f);
        float newY1 = (heightBorder * std::sin(anglen1)) + center.y + (height / 2.0f);

        this->Vertices.push_back(center.x + (width / 2.0f));
        this->Vertices.push_back(center.y + (height / 2.0f));

        this->Vertices.push_back(newX);
        this->Vertices.push_back(newY);

        this->Vertices.push_back(newX1);
        this->Vertices.push_back(newY1);
    }

    // Bottom rectangle
    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f) + heightBorder);

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));


    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f) + heightBorder);

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f) + heightBorder);

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    for (int j = 0; j < numberTriangles; j++) // Bottom Left Quart
    {
        float angle = angleStep * (1 * numberTriangles + j);
        float anglen1 = angleStep * ((1 * numberTriangles + j) + 1);

        float newX = (widthBorder * std::cos(angle)) + center.x - (width / 2.0f);
        float newY = (heightBorder * std::sin(angle)) + center.y + (height / 2.0f);

        float newX1 = (widthBorder * std::cos(anglen1)) + center.x - (width / 2.0f);
        float newY1 = (heightBorder * std::sin(anglen1)) + center.y + (height / 2.0f);

        this->Vertices.push_back(center.x - (width / 2.0f));
        this->Vertices.push_back(center.y + (height / 2.0f));

        this->Vertices.push_back(newX);
        this->Vertices.push_back(newY);

        this->Vertices.push_back(newX1);
        this->Vertices.push_back(newY1);
    }

    // TODO: Add left rectangle

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f) - widthBorder);
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));


    this->Vertices.push_back(center.x - (width / 2.0f) - widthBorder);
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f) - widthBorder);
    this->Vertices.push_back(center.y - (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    for (int j = 0; j < numberTriangles; j++) // Top Left Quart
    {
        float angle = angleStep * (2 * numberTriangles + j);
        float anglen1 = angleStep * ((2 * numberTriangles + j) + 1);

        float newX = (widthBorder * std::cos(angle)) + center.x - (width / 2.0f);
        float newY = (heightBorder * std::sin(angle)) + center.y - (height / 2.0f);

        float newX1 = (widthBorder * std::cos(anglen1)) + center.x - (width / 2.0f);
        float newY1 = (heightBorder * std::sin(anglen1)) + center.y - (height / 2.0f);

        this->Vertices.push_back(center.x - (width / 2.0f));
        this->Vertices.push_back(center.y - (height / 2.0f));

        this->Vertices.push_back(newX);
        this->Vertices.push_back(newY);

        this->Vertices.push_back(newX1);
        this->Vertices.push_back(newY1);
    }

    // TODO: Add top rectangle
    
    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));
    
    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f) - heightBorder);

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    
    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f) - heightBorder);

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f) - heightBorder);

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    for (int j = 0; j < numberTriangles; j++) // Top Right Quart
    {
        float angle = angleStep * (3 * numberTriangles + j);
        float anglen1 = angleStep * ((3 * numberTriangles + j) + 1);

        float newX = (widthBorder * std::cos(angle)) + center.x + (width / 2.0f);
        float newY = (heightBorder * std::sin(angle)) + center.y - (height / 2.0f);

        float newX1 = (widthBorder * std::cos(anglen1)) + center.x + (width / 2.0f);
        float newY1 = (heightBorder * std::sin(anglen1)) + center.y - (height / 2.0f);

        this->Vertices.push_back(center.x + (width / 2.0f));
        this->Vertices.push_back(center.y - (height / 2.0f));

        this->Vertices.push_back(newX);
        this->Vertices.push_back(newY);

        this->Vertices.push_back(newX1);
        this->Vertices.push_back(newY1);
    }

    // TODO: Add right rectangle
    
    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    this->Vertices.push_back(center.x + (width / 2.0f) + widthBorder);
    this->Vertices.push_back(center.y - (height / 2.0f));

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));


    this->Vertices.push_back(center.x + (width / 2.0f) + widthBorder);
    this->Vertices.push_back(center.y - (height / 2.0f));

    this->Vertices.push_back(center.x + (width / 2.0f) + widthBorder);
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    // TODO: Add middle rectangle

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    
    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y + (height / 2.0f));

    this->Vertices.push_back(center.x - (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    this->Vertices.push_back(center.x + (width / 2.0f));
    this->Vertices.push_back(center.y - (height / 2.0f));

    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->Vertices.size(), this->Vertices.data(), GL_STATIC_DRAW);

    glBindVertexArray(this->VAO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}
