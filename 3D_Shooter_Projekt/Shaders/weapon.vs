#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;

out vec3 FragColor;
out vec3 FragNormal;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform float swayTime;
uniform float bobTime;
uniform float recoil;
uniform float aimProgress;

void main()
{
    // FPS weapon is in VIEW SPACE - only rotation, no translation!
    vec4 pos = vec4(aPos, 1.0);
    
    // Apply weapon animations (in view space)
    float swayX = sin(swayTime * 2.0) * 0.005;
    float swayY = cos(swayTime * 1.7) * 0.003;
    float bobY = sin(bobTime * 10.0) * 0.002;
    
    // Recoil effect
    float recoilZ = -recoil * 0.05;
    
    // Aiming position interpolation
    vec3 basePos = vec3(0.35, -0.35, -0.8);
    vec3 aimPos = vec3(0.0, -0.15, -0.5);
    vec3 screenPos = mix(basePos, aimPos, aimProgress);
    
    pos.xyz += screenPos + vec3(swayX, swayY + bobY, recoilZ);
    
    // CRITICAL: Scale for FPS view (very small!)
    pos.xyz *= 0.02;
    
    // Final position
    gl_Position = projection * view * model * pos;
    
    FragColor = aColor;
    FragNormal = aNormal;
}
