#version 460 core

in vec2 TexCoords;

uniform sampler2D image;
uniform vec3 spriteColor;

out vec4 FragColor;

void main()
{    
    FragColor = texture(image, TexCoords) * vec4(spriteColor, 1.0f);
}