#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

// Текстури
uniform sampler2D grassBase;
uniform sampler2D grassVariation;
uniform sampler2D dirt;
uniform sampler2D path;
uniform sampler2D blendMap;

// Режими
uniform int debugMode; // 0 = нормальний, 1 = блендмапа, 2 = нормалі, 3 = UV

void main()
{
    if (debugMode == 1) {
        // Режим перегляду блендмапи
        vec4 blend = texture(blendMap, TexCoords);
        
        // Показуємо блендмапу як колір
        // R = dirt, G = grass, B = path
        FragColor = vec4(blend.rgb, 1.0);
        
        // Виділяємо чорні пікселі червоним
        if (blend.r + blend.g + blend.b < 0.01) {
            FragColor = vec4(1.0, 0.0, 0.0, 1.0);
        }
    }
    else if (debugMode == 2) {
        // Показ нормалей
        vec3 norm = normalize(Normal);
        FragColor = vec4(norm * 0.5 + 0.5, 1.0);
    }
    else if (debugMode == 3) {
        // Показ UV координат
        FragColor = vec4(fract(TexCoords), 0.0, 1.0);
    }
    else {
        // Нормальний режим (спрощений)
        vec3 grassBaseColor = texture(grassBase, TexCoords * 20.0).rgb;
        vec3 dirtColor = texture(dirt, TexCoords * 20.0).rgb;
        vec3 pathColor = texture(path, TexCoords * 6.0).rgb;
        
        vec4 blend = texture(blendMap, TexCoords);
        
        // Захист від чорних пікселів
        float total = blend.r + blend.g + blend.b;
        if (total < 0.01) {
            blend.rgb = vec3(0.0, 1.0, 0.0);
            total = 1.0;
        }
        blend.rgb /= total;
        
        vec3 color = vec3(0.0);
        color += dirtColor * blend.r;
        color += grassBaseColor * blend.g;
        color += pathColor * blend.b;
        
        FragColor = vec4(color, 1.0);
    }
}