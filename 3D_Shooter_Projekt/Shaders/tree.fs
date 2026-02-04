#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D diffuseTex;

void main()
{
    vec4 color = texture(diffuseTex, TexCoord);
    if (color.a < 0.1)
        discard;

    FragColor = color;
}
