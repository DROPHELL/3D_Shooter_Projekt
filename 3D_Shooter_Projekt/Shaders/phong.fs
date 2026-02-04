#version 330 core
in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform sampler2D diffuseMap;
uniform vec3 lightDir;
uniform vec3 fogColor;
uniform float fogNear;
uniform float fogFar;

void main()
{
    vec4 tex = texture(diffuseMap, TexCoord);
    if (tex.a < 0.1)
        discard;

    vec3 N = normalize(Normal);
    float diff = max(dot(N, -lightDir), 0.3);
    vec3 color = tex.rgb * diff;

    float distance = length(FragPos);
    float fogFactor = clamp((fogFar - distance) / (fogFar - fogNear), 0.0, 1.0);
    color = mix(fogColor, color, fogFactor);

    FragColor = vec4(color, 1.0);
}
