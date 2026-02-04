#include "Renderer.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "core/camera.h"

Renderer::Renderer() {
    // Ініціалізація матриць
    view = glm::mat4(1.0f);

    // Стандартна проекція
    projection = glm::perspective(
        glm::radians(75.0f),
        16.0f / 9.0f,
        0.1f,
        500.0f
    );

    // Стандартні налаштування OpenGL
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_MULTISAMPLE); // MSAA, якщо підтримується

    std::cout << "Renderer initialized" << std::endl;
}

Renderer::~Renderer() {
    std::cout << "Renderer destroyed" << std::endl;
}

void Renderer::BeginFrame(const glm::vec4& color) {
    // Очищення буферів
    glClearColor(color.r, color.g, color.b, color.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Скидання статистики
    ResetStats();
}

void Renderer::EndFrame() {
    // Можна додати post-processing або UI тут
    // Наприклад, рендеринг UI завжди в кінці
}

void Renderer::SetCamera(const Camera& camera) {
    view = camera.GetViewMatrix();
    cameraPosition = camera.GetPosition();
}

void Renderer::SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane) {
    projection = glm::perspective(
        glm::radians(fov),
        aspectRatio,
        nearPlane,
        farPlane
    );
}

void Renderer::ResetStats() {
    stats.drawCalls = 0;
    stats.triangleCount = 0;
    stats.vertexCount = 0;
}

void Renderer::SetViewport(int x, int y, int width, int height) {
    glViewport(x, y, width, height);
}

void Renderer::EnableDepthTest(bool enable) {
    if (enable != depthTestEnabled) {
        if (enable) {
            glEnable(GL_DEPTH_TEST);
        }
        else {
            glDisable(GL_DEPTH_TEST);
        }
        depthTestEnabled = enable;
    }
}

void Renderer::EnableBlending(bool enable) {
    if (enable != blendingEnabled) {
        if (enable) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }
        else {
            glDisable(GL_BLEND);
        }
        blendingEnabled = enable;
    }
}

void Renderer::EnableCulling(bool enable, bool cullBack) {
    if (enable != cullingEnabled) {
        if (enable) {
            glEnable(GL_CULL_FACE);
            glCullFace(cullBack ? GL_BACK : GL_FRONT);
        }
        else {
            glDisable(GL_CULL_FACE);
        }
        cullingEnabled = enable;
    }
}