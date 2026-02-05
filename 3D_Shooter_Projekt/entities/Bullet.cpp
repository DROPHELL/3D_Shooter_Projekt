#include "Bullet.h"
#include "graphics/Renderer.h"
#include "loaders/AssetManager.h"
#include "graphics/Shader.h"
#include <glad/glad.h>

unsigned int Bullet::sharedVao = 0;
unsigned int Bullet::sharedVbo = 0;
unsigned int Bullet::tracerVao = 0;
unsigned int Bullet::tracerVbo = 0;
int Bullet::sharedRefCount = 0;

Bullet::Bullet(const glm::vec3& startPos, const glm::vec3& velocity)
    : velocity(velocity) {
    SetPosition(startPos);
    SetScale(glm::vec3(0.08f));

    if (sharedVao == 0) {
        float vertices[] = {
            -0.5f, -0.5f, -0.5f,
             0.5f, -0.5f, -0.5f,
             0.5f,  0.5f, -0.5f,
             0.5f,  0.5f, -0.5f,
            -0.5f,  0.5f, -0.5f,
            -0.5f, -0.5f, -0.5f,

            -0.5f, -0.5f,  0.5f,
             0.5f, -0.5f,  0.5f,
             0.5f,  0.5f,  0.5f,
             0.5f,  0.5f,  0.5f,
            -0.5f,  0.5f,  0.5f,
            -0.5f, -0.5f,  0.5f,

            -0.5f,  0.5f,  0.5f,
            -0.5f,  0.5f, -0.5f,
            -0.5f, -0.5f, -0.5f,
            -0.5f, -0.5f, -0.5f,
            -0.5f, -0.5f,  0.5f,
            -0.5f,  0.5f,  0.5f,

             0.5f,  0.5f,  0.5f,
             0.5f,  0.5f, -0.5f,
             0.5f, -0.5f, -0.5f,
             0.5f, -0.5f, -0.5f,
             0.5f, -0.5f,  0.5f,
             0.5f,  0.5f,  0.5f,

            -0.5f, -0.5f, -0.5f,
             0.5f, -0.5f, -0.5f,
             0.5f, -0.5f,  0.5f,
             0.5f, -0.5f,  0.5f,
            -0.5f, -0.5f,  0.5f,
            -0.5f, -0.5f, -0.5f,

            -0.5f,  0.5f, -0.5f,
             0.5f,  0.5f, -0.5f,
             0.5f,  0.5f,  0.5f,
             0.5f,  0.5f,  0.5f,
            -0.5f,  0.5f,  0.5f,
            -0.5f,  0.5f, -0.5f
        };

        glGenVertexArrays(1, &sharedVao);
        glGenBuffers(1, &sharedVbo);

        glBindVertexArray(sharedVao);
        glBindBuffer(GL_ARRAY_BUFFER, sharedVbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glBindVertexArray(0);
    }

    if (tracerVao == 0) {
        float tracerVerts[] = {
            -0.5f, -0.5f, 0.0f,
             0.5f, -0.5f, 0.0f,
            -0.5f,  0.5f, 1.0f,
             0.5f,  0.5f, 1.0f
        };

        glGenVertexArrays(1, &tracerVao);
        glGenBuffers(1, &tracerVbo);

        glBindVertexArray(tracerVao);
        glBindBuffer(GL_ARRAY_BUFFER, tracerVbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(tracerVerts), tracerVerts, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glBindVertexArray(0);
    }

    ++sharedRefCount;
}

Bullet::~Bullet() {
    --sharedRefCount;
    if (sharedRefCount <= 0 && sharedVao != 0) {
        glDeleteVertexArrays(1, &sharedVao);
        glDeleteBuffers(1, &sharedVbo);
        sharedVao = 0;
        sharedVbo = 0;
        if (tracerVao != 0) {
            glDeleteVertexArrays(1, &tracerVao);
            glDeleteBuffers(1, &tracerVbo);
            tracerVao = 0;
            tracerVbo = 0;
        }
    }
}

void Bullet::Update(float deltaTime) {
    if (!alive) {
        return;
    }

    SetPosition(GetPosition() + velocity * deltaTime);
    lifetime -= deltaTime;
    if (lifetime <= 0.0f) {
        alive = false;
    }
}

void Bullet::Render(Renderer& renderer) {
    Shader* shader = AssetManager::GetShader("bullet_color");
    if (!shader) {
        return;
    }

    shader->Use();
    shader->SetMat4("model", GetModelMatrix());
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("objectColor", glm::vec3(1.0f, 0.3f, 0.1f));
    shader->SetFloat("alpha", 1.0f);

    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    glDisable(GL_CULL_FACE);

    glBindVertexArray(sharedVao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    renderer.RegisterDrawCall(36, 12);

    if (cullWasEnabled) {
        glEnable(GL_CULL_FACE);
    }

    glm::vec3 direction = glm::normalize(velocity);
    if (glm::length(direction) > 0.0001f && tracerVao != 0) {
        glm::vec3 up = glm::abs(direction.y) > 0.98f ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
        glm::vec3 right = glm::normalize(glm::cross(up, direction));
        glm::vec3 realUp = glm::normalize(glm::cross(direction, right));
        glm::vec3 start = GetPosition() - direction * tracerLength;

        glm::mat4 tracerModel(1.0f);
        tracerModel[0] = glm::vec4(right * 0.05f, 0.0f);
        tracerModel[1] = glm::vec4(realUp * 0.05f, 0.0f);
        tracerModel[2] = glm::vec4(direction * tracerLength, 0.0f);
        tracerModel[3] = glm::vec4(start, 1.0f);

        shader->Use();
        shader->SetMat4("model", tracerModel);
        shader->SetMat4("view", renderer.GetView());
        shader->SetMat4("projection", renderer.GetProjection());
        shader->SetVec3("objectColor", glm::vec3(1.0f, 0.85f, 0.25f));
        shader->SetFloat("alpha", 0.8f);

        GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
        glDisable(GL_DEPTH_TEST);

        glBindVertexArray(tracerVao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glBindVertexArray(0);

        renderer.RegisterDrawCall(4, 2);

        if (depthWasEnabled) {
            glEnable(GL_DEPTH_TEST);
        }
        if (!blendWasEnabled) {
            glDisable(GL_BLEND);
        }
    }
}
