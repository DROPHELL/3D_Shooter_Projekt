#version 330 core

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform sampler2D diffuseMap;
uniform vec3 lightDir;

void main()
{
    vec3 color = texture(diffuseMap, TexCoord).rgb;
    vec3 N = normalize(Normal);
    float diff = max(dot(N, -lightDir), 0.3);
    FragColor = vec4(color * diff, 1.0);
}
