#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D diffuseMap;
uniform vec3 lightDir;
uniform vec3 fogColor;
uniform float fogNear;
uniform float fogFar;

void main() {
    vec4 texColor = texture(diffuseMap, TexCoord);
    
    // Alpha test для прозорих частин
    if (texColor.a < 0.1)
        discard;
    
    // Просте освітлення
    vec3 N = normalize(Normal);
    float diff = max(dot(N, -lightDir), 0.3);
    vec3 result = texColor.rgb * diff;

    // Додамо невелику варіацію кольору
    result *= 0.9 + 0.2 * sin(TexCoord.x * 10.0 + TexCoord.y * 10.0);
    result *= vec3(0.9, 0.95, 0.9);

    float distance = length(FragPos);
    float fogFactor = clamp((fogFar - distance) / (fogFar - fogNear), 0.0, 1.0);
    vec3 finalColor = mix(fogColor, result, fogFactor);

    FragColor = vec4(finalColor, texColor.a);
}