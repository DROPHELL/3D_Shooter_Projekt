#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;
in float FogFactor;
in float FogDistance;

uniform sampler2D diffuseMap;
uniform vec3 lightDir;
uniform vec3 uFogColor;
uniform float uFogStart;
uniform float uFogEnd;
uniform float uFogDensity;
uniform int uFogQuality;
uniform int uTonemapEnabled;
uniform float uExposure;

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
        finalColor = result;
    } else {
        finalColor = mix(uFogColor, result, fogFactor);
    }

    if (uTonemapEnabled == 1) {
        finalColor = vec3(1.0) - exp(-finalColor * uExposure);
    }
    FragColor = vec4(finalColor, texColor.a);
    gl_FragDepth = gl_FragCoord.z;
}