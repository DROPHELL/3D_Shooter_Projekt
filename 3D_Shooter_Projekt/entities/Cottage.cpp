#include "Cottage.h"
#include "graphics/Renderer.h"
#include "graphics/Shader.h"
#include "graphics/Texture.h"
#include "loaders/ModelLoader.h"
#include "loaders/AssetManager.h"
#include <glad/glad.h>
#include <iostream>

Cottage::Cottage() = default;

Cottage::~Cottage() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
}

void Cottage::Initialize() {
    ModelLoader::LoadOBJ(modelPath, vao, vbo, vertexCount);

    try {
        diffuseTexture = std::make_shared<Texture>(diffusePath, false);
    }
    catch (const std::exception& e) {
        std::cout << "Error loading cottage texture: " << e.what() << std::endl;
    }
}

void Cottage::Update(float deltaTime) {
    (void)deltaTime;
}

void Cottage::Render(Renderer& renderer) {
    if (vao == 0 || vertexCount == 0) {
        return;
    }

    Shader* shader = AssetManager::GetShader("cottage");
    if (!shader) {
        return;
    }

    if (glm::length(GetPosition() - renderer.GetCameraPosition()) > 300.0f) {
        return;
    }

    shader->Use();
    shader->SetMat4("model", GetModelMatrix());
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("viewPos", renderer.GetCameraPosition());
    shader->SetVec3("lightDir", glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f)));
    renderer.ApplyFog(*shader);
    renderer.ApplyTonemap(*shader);

    if (diffuseTexture) {
        diffuseTexture->Bind(0);
        shader->SetInt("diffuseMap", 0);
    }

    GLboolean depthTestWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);

    renderer.RegisterDrawCall(static_cast<uint32_t>(vertexCount),
        static_cast<uint32_t>(vertexCount / 3));

    if (!depthTestWasEnabled) {
        glDisable(GL_DEPTH_TEST);
    }
    if (cullWasEnabled) {
        glEnable(GL_CULL_FACE);
    }
}
