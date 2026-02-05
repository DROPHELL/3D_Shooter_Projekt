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
    vec4 tex = texture(diffuseMap, TexCoord);
    if (tex.a < 0.1)
        discard;

    vec3 N = normalize(Normal);
    float diff = max(dot(N, -lightDir), 0.3);
    vec3 color = tex.rgb * diff;

    float fogFactor = FogFactor;
    if (uFogQuality == 0) {
        fogFactor = 1.0;
    } else if (uFogQuality == 3) {
        fogFactor = clamp(exp(-uFogDensity * FogDistance), 0.0, 1.0);
    } else if (uFogQuality == 1 && FogDistance < uFogStart) {
        fogFactor = 1.0;
    }

    if (fogFactor <= 0.05) {
        color = uFogColor;
    } else if (fogFactor < 0.95) {
        color = mix(uFogColor, color, fogFactor);
    }

    if (uTonemapEnabled == 1) {
        color = vec3(1.0) - exp(-color * uExposure);
    }
    FragColor = vec4(color, 1.0);
    gl_FragDepth = gl_FragCoord.z;
}
