#version 460 core

in vec2 TexCoords;

uniform sampler2D image;
uniform vec3 spriteColor;
uniform int textureToggle;
uniform int useBGColor;

out vec4 FragColor;

void main()
{   
    vec4 color = vec4(spriteColor, 1.0f);

    if (useBGColor == 0) {
        color.a = 0.0f;
    }

    if (textureToggle == 1) {
        FragColor = texture(image, TexCoords) * color;
    } else {
        FragColor = color;
    }
}