#version 330 core

in vec3 FragColor;
in vec3 FragNormal;

out vec4 FinalColor;

uniform vec3 lightDir;
uniform vec3 viewPos;

void main()
{
    // Simple lighting
    vec3 normal = normalize(FragNormal);
    float diff = max(dot(normal, lightDir), 0.2);
    
    vec3 result = FragColor * diff;
    FinalColor = vec4(result, 1.0);
}
