#version 330 core

in vec2 TexCoord;
in float FogFactor;
in float FogDistance;
out vec4 FragColor;

uniform sampler2D blendMap;
uniform sampler2D grassTex;
uniform sampler2D dirtTex;
uniform sampler2D pathTex;
uniform sampler2D mudTex;
uniform sampler2D grassFlowersTex;

uniform float textureScale;
uniform bool debugBlendMap;
uniform vec3 uFogColor;
uniform float uFogStart;
uniform float uFogEnd;
uniform float uFogDensity;
uniform int uFogQuality;
uniform int uTonemapEnabled;
uniform float uExposure;

void main()
{
    vec2 uv = TexCoord * textureScale;
    vec4 blend = texture(blendMap, TexCoord);

    if (debugBlendMap) {
        FragColor = vec4(blend.rgb, 1.0);
        return;
    }

    float grassAmount = blend.r * 1.2 + 0.4;
    float flowerAmount = blend.g * 0.75;
    float pathAmount  = blend.b * 0.8;
    float mudAmount = blend.a * 0.25;

    grassAmount = clamp(grassAmount, 0.0, 1.0);

    vec4 grass = texture(grassTex, uv) * vec4(0.85, 1.05, 0.85, 1.0);
    vec4 dirt  = texture(dirtTex,  uv) * vec4(0.8, 0.9, 0.8, 1.0);
    vec4 mud   = texture(mudTex,   uv) * vec4(0.75, 0.85, 0.75, 1.0);
    vec4 flowers = texture(grassFlowersTex, uv) * vec4(0.95, 1.1, 0.95, 1.0);
    vec4 path  = texture(pathTex,  uv) * 0.75;
    vec4 softPath = mix(grass, path, 0.6);

    vec4 color = grass * grassAmount;
    color = mix(color, flowers, flowerAmount);
    color = mix(color, dirt, 0.15);
    color = mix(color, mud, mudAmount * 0.6);
    color = mix(color, softPath, pathAmount);

    vec3 litColor = (color * vec4(1.0, 1.05, 1.0, 1.0)).rgb + vec3(0.03);
    float fogFactor = FogFactor;
    if (uFogQuality == 0) {
        fogFactor = 1.0;
    } else if (uFogQuality == 3) {
        fogFactor = clamp(exp(-uFogDensity * FogDistance), 0.0, 1.0);
    } else if (uFogQuality == 1 && FogDistance < uFogStart) {
        fogFactor = 1.0;
    }

    fogFactor = smoothstep(0.0, 1.0, fogFactor);
    vec3 finalColor = mix(uFogColor, litColor, fogFactor);
    if (uTonemapEnabled == 1) {
        finalColor = vec3(1.0) - exp(-finalColor * uExposure);
    }
    FragColor = vec4(finalColor, 1.0);
}

