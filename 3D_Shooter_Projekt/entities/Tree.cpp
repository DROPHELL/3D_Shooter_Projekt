#include "Tree.h"
#include <glad/glad.h>
#include <stdexcept>
#include <iostream>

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

    if (glm::length(GetPosition() - renderer.GetCameraPosition()) > 200.0f) {
        return;
    }

    shader->Use();

    shader->SetMat4("model", GetModelMatrix());
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("lightDir", glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f)));
    shader->SetVec3("fogColor", glm::vec3(0.65f, 0.7f, 0.75f));
    shader->SetFloat("fogNear", 80.0f);
    shader->SetFloat("fogFar", 260.0f);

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

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);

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