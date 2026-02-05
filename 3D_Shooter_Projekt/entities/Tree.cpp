#include "Tree.h"
#include <glad/glad.h>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <cmath>

#include "graphics/shader.h"
#include "graphics/Texture.h"
#include "graphics/Renderer.h"
#include "loaders/ModelLoader.h"
#include "loaders/AssetManager.h"

Tree::Tree() = default;

void Tree::Update(float deltaTime) {
    (void)deltaTime;
}

Tree::Tree(const std::string& modelPath, const std::string& texturePath)
    : modelPath(modelPath), texturePath(texturePath) {
}

std::unordered_map<std::string, Tree::MeshCache> Tree::meshCache;
unsigned int Tree::lowLodVao = 0;
unsigned int Tree::lowLodVbo = 0;
int Tree::lowLodVertexCount = 0;
int Tree::lowLodRefCount = 0;

Tree::~Tree() {
    auto it = meshCache.find(modelPath);
    if (it != meshCache.end()) {
        it->second.refCount--;
        if (it->second.refCount <= 0) {
            if (it->second.vao != 0) glDeleteVertexArrays(1, &it->second.vao);
            if (it->second.vbo != 0) glDeleteBuffers(1, &it->second.vbo);
            meshCache.erase(it);
        }
    }

    lowLodRefCount--;
    if (lowLodRefCount <= 0) {
        if (lowLodVao != 0) glDeleteVertexArrays(1, &lowLodVao);
        if (lowLodVbo != 0) glDeleteBuffers(1, &lowLodVbo);
        lowLodVao = 0;
        lowLodVbo = 0;
        lowLodVertexCount = 0;
        lowLodRefCount = 0;
    }
}

void Tree::Initialize() {
    auto& entry = meshCache[modelPath];
    if (entry.refCount == 0) {
        ModelLoader::LoadOBJ(modelPath, entry.vao, entry.vbo, entry.vertexCount);
    }

    entry.refCount++;
    vao = entry.vao;
    vbo = entry.vbo;
    vertexCount = entry.vertexCount;

    if (lowLodRefCount == 0) {
        std::vector<float> lodVertices = {
            -0.5f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
             0.5f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f,
             0.5f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,

             0.5f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
            -0.5f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f,
            -0.5f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f
        };

        lowLodVertexCount = static_cast<int>(lodVertices.size() / 8);
        glGenVertexArrays(1, &lowLodVao);
        glGenBuffers(1, &lowLodVbo);

        glBindVertexArray(lowLodVao);
        glBindBuffer(GL_ARRAY_BUFFER, lowLodVbo);
        glBufferData(GL_ARRAY_BUFFER, lodVertices.size() * sizeof(float),
            lodVertices.data(), GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
            (void*)(3 * sizeof(float)));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
            (void*)(6 * sizeof(float)));

        glBindVertexArray(0);
    }
    lowLodRefCount++;

    SetScale(glm::vec3(0.1f));

    try {
        texture = std::make_shared<Texture>(texturePath, true);
    }
    catch (const std::exception& e) {
        std::cout << "Error loading tree texture: " << e.what() << std::endl;
    }

    // Налаштування параметрів колізії
    collisionRadius = 1.2f;
    collisionHeight = 5.0f;

    std::cout << "Tree initialized: Model, Vertices: " << vertexCount << std::endl;
}

void Tree::Render(Renderer& renderer) {
    Shader* shader = AssetManager::GetShader("phong");

    if (!shader) {
        std::cerr << "Tree shader not found!" << std::endl;
        return;
    }

    float distanceToCamera = glm::length(GetPosition() - renderer.GetCameraPosition());
    if (distanceToCamera > 200.0f) {
        return;
    }

    const bool useLowLod = distanceToCamera > 80.0f;

    shader->Use();

    glm::mat4 model = GetModelMatrix();
    if (useLowLod) {
        glm::vec3 toCamera = renderer.GetCameraPosition() - GetPosition();
        float angle = std::atan2(toCamera.x, toCamera.z);
        model = glm::mat4(1.0f);
        model = glm::translate(model, GetPosition() - glm::vec3(0.0f, collisionHeight * 0.5f, 0.0f));
        model = glm::rotate(model, angle, glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(collisionRadius * 2.0f, collisionHeight, 1.0f));
    }

    shader->SetMat4("model", model);
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("viewPos", renderer.GetCameraPosition());
    shader->SetVec3("lightDir", glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f)));
    renderer.ApplyFog(*shader);
    renderer.ApplyTonemap(*shader);

    if (texture) {
        texture->Bind(0);
        shader->SetInt("diffuseMap", 0);
    }

    GLboolean depthTestWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);

    const int drawVertexCount = useLowLod ? lowLodVertexCount : vertexCount;
    glBindVertexArray(useLowLod ? lowLodVao : vao);
    glDrawArrays(GL_TRIANGLES, 0, drawVertexCount);
    glBindVertexArray(0);

    renderer.RegisterDrawCall(static_cast<uint32_t>(drawVertexCount),
        static_cast<uint32_t>(drawVertexCount / 3));

    if (!depthTestWasEnabled) {
        glDisable(GL_DEPTH_TEST);
    }
    if (cullWasEnabled) {
        glEnable(GL_CULL_FACE);
    }
    if (blendWasEnabled) {
        glEnable(GL_BLEND);
    }
}