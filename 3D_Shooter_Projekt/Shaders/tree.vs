#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 viewPos;
uniform float uFogStart;
uniform float uFogEnd;

out vec2 TexCoord;
out float FogFactor;
out float FogDistance;

void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);
    TexCoord = aTexCoord;
    vec3 delta = worldPos.xyz - viewPos;
    float distance = sqrt(dot(delta, delta));
    float fogFactor = clamp((uFogEnd - distance) / (uFogEnd - uFogStart), 0.0, 1.0);
    FogFactor = floor(fogFactor * 8.0) / 8.0;
    FogDistance = distance;
    gl_Position = projection * view * worldPos;
}
