#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;

uniform sampler2D diffuseMap;
uniform float muzzleFlashIntensity;

void main() {
    // Базовий колір (якщо немає текстури)
    vec3 color = vec3(0.3, 0.3, 0.3);
    
    // Спроба використати текстуру
    vec4 texColor = texture(diffuseMap, TexCoord);
    if (texColor.a > 0.1) {
        color = texColor.rgb;
    }
    
    // Додаємо дульне полум'я (якщо є)
    if (muzzleFlashIntensity > 0.0) {
        // Простий ефект полум'я біля дула
        float flame = max(0.0, 1.0 - length(TexCoord - vec2(0.8, 0.5)) * 5.0);
        color += vec3(1.0, 0.7, 0.3) * flame * muzzleFlashIntensity;
    }
    
    // Просте освітлення
    vec3 lightDir = normalize(vec3(0.5, -1.0, 0.0));
    float diff = max(dot(normalize(Normal), lightDir), 0.3);
    vec3 ambient = vec3(0.4);
    
    vec3 result = (ambient + diff) * color;
    
    FragColor = vec4(result, 1.0);
}