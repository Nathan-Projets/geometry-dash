#include "circle.hpp"

Circle::Circle(Shader &shader) : Size(glm::vec2(10.0f)), Position(glm::vec2(0.0f)), Color(glm::vec3(1.0f)), Rotation(0.0f)
{
    this->shader = shader;
    this->initRenderData();
}

Circle::~Circle()
{
    glDeleteVertexArrays(1, &this->VAO);
}

void Circle::Draw(OrthographicCamera &camera)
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

void Circle::initRenderData()
{
    unsigned int VBO;

    int numberTriangles = 12 * 4; // number of triangles per quart * 4 quarts
    float angleStep = (2.0f * M_PI) / numberTriangles;
    float radius = 0.5f;
    float center = 0.5f;

    for (int i = 0; i < numberTriangles; i++) // Unit Circle Vertices 0 to 1
    {
        float angle = angleStep * i;
        float anglen1 = angleStep * (i + 1);

        float newX = (radius * std::cos(angle)) + center;
        float newY = (radius * std::sin(angle)) + center;

        float newX1 = (radius * std::cos(anglen1)) + center;
        float newY1 = (radius * std::sin(anglen1)) + center;

        this->Vertices.push_back(center);
        this->Vertices.push_back(center);

        this->Vertices.push_back(newX);
        this->Vertices.push_back(newY);

        this->Vertices.push_back(newX1);
        this->Vertices.push_back(newY1);
    }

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
