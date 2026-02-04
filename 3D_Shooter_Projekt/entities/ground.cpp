// ground.cpp (ВІПРАВЛЕНА ВЕРСІЯ)
#include "ground.h"
#include <glad/glad.h>
#include <vector>
#include <iostream>
#include <cmath>
#include <stb_image.h>
#include "graphics/Renderer.h"
#include "loaders/AssetManager.h"

Ground::Ground() {
    // Конструктор за замовчуванням
}

Ground::~Ground() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (ebo != 0) glDeleteBuffers(1, &ebo);
}

void Ground::Initialize() {
    // Генеруємо сітку землі
    GenerateGrid(300.0f, 240);

    LoadBlendMapData("Assets/Textures/ground/blendMap.png");

    // Встановлюємо позицію
    SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    SetScale(glm::vec3(1.0f, 1.0f, 1.0f));
    SetRotation(glm::vec3(0.0f, 0.0f, 0.0f));

    std::cout << "Ground initialized successfully" << std::endl;
}

void Ground::GenerateGrid(float size, int subdivisions) {
    groundSize = size;
    groundSubdivisions = subdivisions;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    float step = size / subdivisions;
    float halfSize = size / 2.0f;

    // Генерація вершин
    for (int i = 0; i <= subdivisions; i++) {
        for (int j = 0; j <= subdivisions; j++) {
            float x = -halfSize + i * step;
            float z = -halfSize + j * step;

            // Позиція (з невеликою варіацією висоти для реалізму)
            float y = 0.0f;
            float distanceFromCenter = sqrt(x * x + z * z) / halfSize;
            if (distanceFromCenter < 0.95f) {
                float hills = sin(x * 0.04f) * cos(z * 0.04f) * 2.0f;
                float bumps = sin(x * 0.12f + z * 0.09f) * 0.6f;
                float pits = -std::abs(sin(x * 0.02f) * cos(z * 0.02f)) * 1.2f;
                float falloff = 1.0f - glm::smoothstep(0.7f, 0.95f, distanceFromCenter);
                y = (hills + bumps + pits) * falloff;
            }

            // Позиція (3 floats)
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // Нормаль - спочатку як (0, 1, 0), буде перераховуватись пізніше (3 floats)
            vertices.push_back(0.0f);
            vertices.push_back(1.0f);
            vertices.push_back(0.0f);

            // Текстурні координати (2 floats)
            vertices.push_back((float)i / subdivisions);
            vertices.push_back((float)j / subdivisions);
        }
    }

    // Генерація індексів
    for (int i = 0; i < subdivisions; i++) {
        for (int j = 0; j < subdivisions; j++) {
            unsigned int topLeft = i * (subdivisions + 1) + j;
            unsigned int topRight = topLeft + 1;
            unsigned int bottomLeft = (i + 1) * (subdivisions + 1) + j;
            unsigned int bottomRight = bottomLeft + 1;

            // Два трикутники на квадрат
            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);

            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }

    // Обчислення нормалей
    for (size_t i = 0; i < indices.size(); i += 3) {
        // Кожна вершина тепер має 8 floats: pos(3) + normal(3) + texCoord(2)
        unsigned int i0 = indices[i] * 8;
        unsigned int i1 = indices[i + 1] * 8;
        unsigned int i2 = indices[i + 2] * 8;

        glm::vec3 v0(vertices[i0], vertices[i0 + 1], vertices[i0 + 2]);
        glm::vec3 v1(vertices[i1], vertices[i1 + 1], vertices[i1 + 2]);
        glm::vec3 v2(vertices[i2], vertices[i2 + 1], vertices[i2 + 2]);

        glm::vec3 edge1 = v1 - v0;
        glm::vec3 edge2 = v2 - v0;
        glm::vec3 normal = glm::normalize(glm::cross(edge1, edge2));

        // Додаємо нормаль до всіх трьох вершин (за індексом +3, +4, +5)
        for (int k = 0; k < 3; k++) {
            unsigned int idx = indices[i + k] * 8 + 3;
            vertices[idx] = normal.x;
            vertices[idx + 1] = normal.y;
            vertices[idx + 2] = normal.z;
        }
    }

    // Створення OpenGL об'єктів
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    // Вершинний буфер
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);

    // Індексний буфер
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
        indices.data(), GL_STATIC_DRAW);

    // ========== АТРИБУТИ ВЕРШИН (ПРАВИЛЬНИЙ ПОРЯДОК) ==========
    // Location 0: Позиція (3 floats)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    // Location 1: Нормаль (3 floats, offset = 3 * sizeof(float))
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(3 * sizeof(float)));

    // Location 2: Текстурні координати (2 floats, offset = 6 * sizeof(float))
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(6 * sizeof(float)));

    glBindVertexArray(0);

    // ✅ ВИПРАВЛЕННЯ C4267: Правильне приведення типу
    indicesCount = static_cast<unsigned int>(indices.size());
}

void Ground::Update(float deltaTime) {
    // Земля статична, але можна додати анімацію (наприклад, вода)
}

float Ground::GetHeightAt(float worldX, float worldZ) const {
    float halfSize = groundSize * 0.5f;
    glm::vec3 position = GetPosition();
    glm::vec3 scale = GetScale();

    float localX = (worldX - position.x) / scale.x;
    float localZ = (worldZ - position.z) / scale.z;

    if (std::abs(localX) > halfSize || std::abs(localZ) > halfSize) {
        return position.y;
    }

    float y = 0.0f;
    float distanceFromCenter = std::sqrt(localX * localX + localZ * localZ) / halfSize;
    if (distanceFromCenter < 0.95f) {
        float hills = std::sin(localX * 0.04f) * std::cos(localZ * 0.04f) * 2.0f;
        float bumps = std::sin(localX * 0.12f + localZ * 0.09f) * 0.6f;
        float pits = -std::abs(std::sin(localX * 0.02f) * std::cos(localZ * 0.02f)) * 1.2f;
        float falloff = 1.0f - glm::smoothstep(0.7f, 0.95f, distanceFromCenter);
        y = (hills + bumps + pits) * falloff;
    }

    return position.y + y * scale.y;
}

bool Ground::IsRoadAt(float worldX, float worldZ, float threshold) const {
    if (blendData.empty() || blendWidth == 0 || blendHeight == 0 || blendChannels < 3) {
        return false;
    }

    float halfSize = groundSize * 0.5f;
    glm::vec3 position = GetPosition();
    glm::vec3 scale = GetScale();

    float localX = (worldX - position.x) / scale.x;
    float localZ = (worldZ - position.z) / scale.z;

    float u = (localX / groundSize) + 0.5f;
    float v = (localZ / groundSize) + 0.5f;

    if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f) {
        return false;
    }

    int x = static_cast<int>(u * (blendWidth - 1));
    int y = static_cast<int>(v * (blendHeight - 1));
    int index = (y * blendWidth + x) * blendChannels;
    float path = blendData[index + 2] / 255.0f;
    return path > threshold;
}

void Ground::LoadBlendMapData(const std::string& path) {
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &blendWidth, &blendHeight, &blendChannels, 0);
    if (!data) {
        std::cerr << "Failed to load blend map data: " << path << std::endl;
        return;
    }

    blendData.assign(data, data + (blendWidth * blendHeight * blendChannels));
    stbi_image_free(data);
}

void Ground::Render(Renderer& renderer) {
    if (vao == 0) return;

    Shader* shader = AssetManager::GetShader("ground");
    if (!shader) {
        std::cerr << "Ground: Shader не знайдено!" << std::endl;
        return;
    }

    shader->Use();

    shader->SetMat4("model", GetModelMatrix());
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("viewPos", renderer.GetCameraPosition());
    shader->SetVec3("fogColor", glm::vec3(0.65f, 0.7f, 0.75f));
    shader->SetFloat("fogDensity", 0.004f);

    shader->SetBool("useMultipleTextures", true);
    shader->SetFloat("textureScale", 12.0f);
    shader->SetBool("debugBlendMap", false);

    const bool hasGrassTexture = static_cast<bool>(grassTex);
    const bool hasBlendTextures = blendMap && dirtTex && grassTex && pathTex && mudTex;

    shader->SetBool("hasGrassTexture", hasGrassTexture);
    shader->SetBool("hasBlendTextures", hasBlendTextures);

    shader->SetInt("blendMap", 0);
    shader->SetInt("grassTex", 1);
    shader->SetInt("dirtTex", 2);
    shader->SetInt("pathTex", 3);
    shader->SetInt("mudTex", 4);
    shader->SetInt("grassFlowersTex", 5);

    if (blendMap) {
        glActiveTexture(GL_TEXTURE0);
        blendMap->Bind(0);
    }
    if (grassTex) {
        glActiveTexture(GL_TEXTURE1);
        grassTex->Bind(1);
    }
    if (dirtTex) {
        glActiveTexture(GL_TEXTURE2);
        dirtTex->Bind(2);
    }
    if (pathTex) {
        glActiveTexture(GL_TEXTURE3);
        pathTex->Bind(3);
    }
    if (mudTex) {
        glActiveTexture(GL_TEXTURE4);
        mudTex->Bind(4);
    }
    if (grassFlowersTex) {
        glActiveTexture(GL_TEXTURE5);
        grassFlowersTex->Bind(5);
    }

    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    GLboolean depthWritePrev;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthWritePrev);

    glDepthMask(GL_TRUE);
    glDisable(GL_CULL_FACE);

    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    if (cullWasEnabled) glEnable(GL_CULL_FACE);
    glDepthMask(depthWritePrev);

    for (int i = 0; i < 6; ++i) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}

void Ground::SetTextures(std::shared_ptr<Texture> blend,
    std::shared_ptr<Texture> dirt,
    std::shared_ptr<Texture> grass,
    std::shared_ptr<Texture> path,
    std::shared_ptr<Texture> mud,
    std::shared_ptr<Texture> grassFlowers) {
    blendMap = blend;
    dirtTex = dirt;
    grassTex = grass;
    pathTex = path;
    mudTex = mud;
    grassFlowersTex = grassFlowers;
}