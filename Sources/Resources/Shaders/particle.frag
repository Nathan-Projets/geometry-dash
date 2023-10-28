#version 460 core

in vec2 TexCoords;
in vec4 ParticleColor;

out vec4 color;

uniform sampler2D sprite;
uniform bool HasTexture;

void main()
{
    
    if (HasTexture) {
        color = (texture(sprite, TexCoords) * ParticleColor);
    } else {
        color = ParticleColor;
    }
}