#include "Enemy.h"
#include "graphics/Renderer.h"
#include "graphics/Shader.h"
#include "graphics/Texture.h"
#include "entities/ground.h"
#include "loaders/ModelLoader.h"
#include "loaders/AssetManager.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <filesystem>

Enemy::Enemy() = default;

Enemy::~Enemy() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
}

void Enemy::Initialize() {
    if (modelPath.empty()) {
        std::cerr << "Enemy model path is empty" << std::endl;
        return;
    }

    std::string resolvedPath = modelPath;
    std::filesystem::path path(modelPath);
    if (path.has_extension()) {
        std::string ext = path.extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (ext == ".fbx") {
            std::filesystem::path objPath = path;
            objPath.replace_extension(".obj");
            if (std::filesystem::exists(objPath)) {
                resolvedPath = objPath.string();
            }
            else {
                std::cout << "FBX is not supported by ModelLoader. Expected OBJ for: "
                    << modelPath << std::endl;
            }
        }
    }

    ModelLoader::LoadOBJ(resolvedPath, vao, vbo, vertexCount);

    if (!texturePath.empty()) {
        try {
            diffuseTexture = std::make_shared<Texture>(texturePath, true);
        }
        catch (const std::exception& e) {
            std::cout << "Error loading enemy texture: " << e.what() << std::endl;
        }
    }
}

void Enemy::Update(float deltaTime) {
    if (!alive || target == nullptr) {
        return;
    }

    glm::vec3 currentPos = GetPosition();
    glm::vec3 targetPos = target->GetPosition();
    glm::vec3 delta = targetPos - currentPos;
    delta.y = 0.0f;

    float distance = glm::length(delta);
    if (distance > stopDistance) {
        glm::vec3 direction = glm::normalize(delta);
        currentPos += direction * moveSpeed * deltaTime;

        float yaw = std::atan2(direction.x, direction.z);
        SetRotation(glm::vec3(0.0f, yaw, 0.0f));
    }

    if (ground) {
        currentPos.y = ground->GetHeightAt(currentPos.x, currentPos.z) + groundOffset;
    }

    SetPosition(currentPos);
}

void Enemy::Render(Renderer& renderer) {
    if (!alive || vao == 0 || vertexCount == 0) {
        return;
    }

    Shader* shader = AssetManager::GetShader("phong");
    if (!shader) {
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

    GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);

    renderer.RegisterDrawCall(static_cast<uint32_t>(vertexCount),
        static_cast<uint32_t>(vertexCount / 3));

    if (!depthWasEnabled) {
        glDisable(GL_DEPTH_TEST);
    }
    if (!cullWasEnabled) {
        glDisable(GL_CULL_FACE);
    }
}

void Enemy::TakeDamage(int amount) {
    if (!alive) {
        return;
    }

    health -= amount;
    if (health <= 0) {
        health = 0;
        alive = false;
    }
}

void Enemy::OnHit(const RaycastResult& hit) {
    (void)hit;
    health -= 25;
    std::cout << "Enemy HIT! HP = " << health << std::endl;

    if (health <= 0) {
        std::cout << "Enemy DEAD" << std::endl;
        SetAlive(false);
    }
}
