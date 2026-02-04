#include "VegetationEntity.h"
#include <glad/glad.h>
#include <iostream>
#include <random>
#include <cmath>

#include "graphics/shader.h"
#include "graphics/Texture.h"
#include "loaders/AssetManager.h"
#include "graphics/Renderer.h"

// Конструктор
VegetationEntity::VegetationEntity(const std::string& texturePath)
    : texturePath(texturePath) {
    Initialize();
}

VegetationEntity::~VegetationEntity() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (instanceVBO != 0) glDeleteBuffers(1, &instanceVBO);
}

void VegetationEntity::Initialize() {
    // Створюємо quad з нормалями та більшою деталізацією
    std::vector<float> vertices = {
        // Позиція           // Текстурні координати  // Нормаль
        -0.5f, 0.0f, 0.0f,   0.0f, 0.0f,             0.0f, 0.0f, 1.0f,
         0.5f, 0.0f, 0.0f,   1.0f, 0.0f,             0.0f, 0.0f, 1.0f,
         0.5f, 1.0f, 0.0f,   1.0f, 1.0f,             0.0f, 0.0f, 1.0f,

         0.5f, 1.0f, 0.0f,   1.0f, 1.0f,             0.0f, 0.0f, 1.0f,
        -0.5f, 1.0f, 0.0f,   0.0f, 1.0f,             0.0f, 0.0f, 1.0f,
        -0.5f, 0.0f, 0.0f,   0.0f, 0.0f,             0.0f, 0.0f, 1.0f,

         0.0f, 0.0f, -0.5f,  0.0f, 0.0f,             1.0f, 0.0f, 0.0f,
         0.0f, 0.0f,  0.5f,  1.0f, 0.0f,             1.0f, 0.0f, 0.0f,
         0.0f, 1.0f,  0.5f,  1.0f, 1.0f,             1.0f, 0.0f, 0.0f,

         0.0f, 1.0f,  0.5f,  1.0f, 1.0f,             1.0f, 0.0f, 0.0f,
         0.0f, 1.0f, -0.5f,  0.0f, 1.0f,             1.0f, 0.0f, 0.0f,
         0.0f, 0.0f, -0.5f,  0.0f, 0.0f,             1.0f, 0.0f, 0.0f
    };

    // Створюємо VAO і VBO
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);

    // Вершинний буфер
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);

    // Атрибути вершин
    // Позиція
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    // Текстурні координати
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(3 * sizeof(float)));

    // Нормаль
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(5 * sizeof(float)));

    // Завантажуємо текстуру
    try {
        texture = std::make_shared<Texture>(texturePath, true);
        std::cout << "Vegetation texture loaded: " << texturePath << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Failed to load vegetation texture: " << e.what() << std::endl;
        // Використовуємо просту текстуру
    }

    vertexCount = static_cast<int>(vertices.size() / 8);

    // Ініціалізуємо інстансинг (заглушка)
    instanceCount = 1;
    glGenBuffers(1, &instanceVBO);

    // Ініціалізація змінних для вітру
    windTime = 0.0f;
    windStrength = 1.0f;
    windSpeed = 1.5f; // Додаємо змінну швидкості вітру
    currentWindEffect = 0.0f;
    useWindEffect = true;
    billboardType = 0;

    glBindVertexArray(0);
}

void VegetationEntity::Update(float deltaTime) {
    if (useWindEffect) {
        UpdateWindEffect(deltaTime);
    }
}

void VegetationEntity::UpdateWindEffect(float deltaTime) {
    if (!useWindEffect) return;

    // Оновлюємо таймер вітру
    windTime += deltaTime * windSpeed;

    // Обмежуємо значення, щоб уникнути переповнення
    if (windTime > 1000.0f) {
        windTime = fmod(windTime, 1000.0f);
    }

    // Обчислюємо поточну силу вітру (синусоїда + шум)
    float baseWind = sin(windTime) * windStrength;
    float noise = sin(windTime * 1.7f) * 0.3f * windStrength;

    currentWindEffect = baseWind + noise;

    // Для debug виводу (можна прибрати)
    static float debugTimer = 0.0f;
    debugTimer += deltaTime;
    if (debugTimer > 2.0f) {
        std::cout << "Vegetation wind effect: " << currentWindEffect
            << " (time: " << windTime << ")" << std::endl;
        debugTimer = 0.0f;
    }
}

void VegetationEntity::Render(Renderer& renderer) {
    // ТИМЧАСОВЕ РІШЕННЯ: використовуємо AssetManager
    Shader* shader = AssetManager::GetShader("vegetation");
    if (!shader) {
        shader = AssetManager::GetShader("phong");  // fallback
    }

    if (!shader) {
        std::cerr << "Vegetation shader not found!" << std::endl;
        return;
    }

    float distanceToCamera = glm::length(GetPosition() - renderer.GetCameraPosition());
    if (distanceToCamera > 120.0f) {
        return;
    }

    shader->Use();

    // Встановлюємо матрицю моделі
    shader->SetMat4("model", GetModelMatrix());
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("lightDir", glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f)));
    shader->SetVec3("fogColor", glm::vec3(0.65f, 0.7f, 0.75f));
    shader->SetFloat("fogNear", 70.0f);
    shader->SetFloat("fogFar", 240.0f);

    // Встановлюємо параметри
    shader->SetFloat("windTime", windTime);
    shader->SetFloat("windStrength", useWindEffect ? currentWindEffect : 0.0f);
    shader->SetInt("billboardType", billboardType);

    // Прив'язуємо текстуру
    if (texture) {
        texture->Bind(0);
        shader->SetInt("diffuseMap", 0);
    }

    // Включаємо blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Відключаємо culling для трав (вона має бути видима з обох сторін)
    glDisable(GL_CULL_FACE);

    // Рендеримо екземпляри
    glBindVertexArray(vao);
    glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);
    glBindVertexArray(0);

    // Повертаємо стан OpenGL
    glEnable(GL_CULL_FACE);
    glDisable(GL_BLEND);
}