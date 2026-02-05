#version 330 core

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;
in float FogFactor;
in float FogDistance;

out vec4 FragColor;

uniform sampler2D diffuseMap;
uniform vec3 lightDir;
uniform vec3 uFogColor;
uniform float uFogStart;
uniform float uFogEnd;
uniform float uFogDensity;
uniform int uFogQuality;
uniform int uTonemapEnabled;
uniform float uExposure;

void main()
{
    vec3 color = texture(diffuseMap, TexCoord).rgb;
    vec3 N = normalize(Normal);
    float diff = max(dot(N, -lightDir), 0.3);
    vec3 litColor = color * diff;
    float fogFactor = FogFactor;
    if (uFogQuality == 0) {
        fogFactor = 1.0;
    } else if (uFogQuality == 3) {
        fogFactor = clamp(exp(-uFogDensity * FogDistance), 0.0, 1.0);
    } else if (uFogQuality == 1 && FogDistance < uFogStart) {
        fogFactor = 1.0;
    }

    vec3 finalColor;
    if (fogFactor <= 0.05) {
        finalColor = uFogColor;
    } else if (fogFactor >= 0.95) {
        finalColor = litColor;
    } else {
        finalColor = mix(uFogColor, litColor, fogFactor);
    }

    if (uTonemapEnabled == 1) {
        finalColor = vec3(1.0) - exp(-finalColor * uExposure);
    }
    FragColor = vec4(finalColor, 1.0);
    gl_FragDepth = gl_FragCoord.z;
}
