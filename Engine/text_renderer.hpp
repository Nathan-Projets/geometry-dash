#ifndef TEXT_RENDERER_HPP
#define TEXT_RENDERER_HPP

#include <map>
#include <iostream>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

#include "texture.hpp"
#include "shader.hpp"
#include "resource_manager.hpp"

/// Holds all state information relevant to a character as loaded using FreeType
struct Character
{
    unsigned int TextureID; // ID handle of the glyph texture
    glm::ivec2 Size;        // size of glyph
    glm::ivec2 Bearing;     // offset from baseline to left/top of glyph
    unsigned int Advance;   // horizontal offset to advance to next glyph
};

enum Alignment
{
    CENTER,
    START
};

// A renderer class for rendering text displayed by a font loaded using the
// FreeType library. A single font is loaded, processed into a list of Character
// items for later rendering.
class TextRenderer
{
public:
    // holds a list of pre-compiled Characters
    std::map<char, Character> Characters;
    // shader used for text rendering
    Shader TextShader;
    glm::mat<4, 4, glm::f32, glm::packed_highp> Projection;
    // constructor
    TextRenderer(unsigned int width, unsigned int height);
    ~TextRenderer();
    // pre-compiles a list of characters from the given font
    void Load(std::string font, unsigned int fontSize);
    // renders a string of text using the precompiled list of characters
    int RenderText(std::string text, float x, float y, float scale, glm::vec3 color = glm::vec3(1.0f));
    void RenderText(std::string text, float x, float y, float scale, glm::vec3 color = glm::vec3(1.0f), int align = 0);

    auto getCharacters() { return this->Characters; }
    auto getProjection() { return this->Projection; }

    // calculate how much pixels the text will take on the screen
    glm::vec2 computeSizeText(std::string content, float scale);

private:
    // render state
    unsigned int VAO, VBO;
};

#endif