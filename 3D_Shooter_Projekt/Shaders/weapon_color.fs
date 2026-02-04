#version 330 core

out vec4 FragColor;

in vec3 Normal;

uniform vec3 objectColor;

void main()
{
    vec3 lightDir = normalize(vec3(0.3, 1.0, 0.5));
    float diff = max(dot(normalize(Normal), lightDir), 0.0);
    vec3 color = objectColor * (0.4 + diff * 0.6);
    FragColor = vec4(color, 1.0);
}
