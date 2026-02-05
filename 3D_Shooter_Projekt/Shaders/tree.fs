#version 330 core
in vec2 TexCoord;
in float FogFactor;
in float FogDistance;
out vec4 FragColor;

uniform sampler2D diffuseTex;
uniform vec3 uFogColor;
uniform float uFogStart;
uniform float uFogEnd;
uniform float uFogDensity;
uniform int uFogQuality;
uniform int uTonemapEnabled;
uniform float uExposure;

void main()
{
    vec4 color = texture(diffuseTex, TexCoord);
    if (color.a < 0.1)
        discard;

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
        finalColor = color.rgb;
    } else {
        finalColor = mix(uFogColor, color.rgb, fogFactor);
    }

    if (uTonemapEnabled == 1) {
        finalColor = vec3(1.0) - exp(-finalColor * uExposure);
    }
    FragColor = vec4(finalColor, color.a);
    gl_FragDepth = gl_FragCoord.z;
}
