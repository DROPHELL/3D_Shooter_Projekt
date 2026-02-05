#include "Renderer.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <chrono>

#include "core/camera.h"
#include "graphics/shader.h"

Renderer::Renderer() {
    
    view = glm::mat4(1.0f);

  
    projection = glm::perspective(
        glm::radians(75.0f),
        16.0f / 9.0f,
        0.1f,
        500.0f
    );


    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_MULTISAMPLE); 

    glGenQueries(1, &gpuQueryStart);
    glGenQueries(1, &gpuQueryEnd);

    std::cout << "Renderer initialized" << std::endl;
}

Renderer::~Renderer() {
    if (gpuQueryStart != 0) {
        glDeleteQueries(1, &gpuQueryStart);
    }
    if (gpuQueryEnd != 0) {
        glDeleteQueries(1, &gpuQueryEnd);
    }
    std::cout << "Renderer destroyed" << std::endl;
}

void Renderer::BeginFrame(const glm::vec4& color) {
   
    glClearColor(color.r, color.g, color.b, color.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   
    ResetStats();

    frameStart = std::chrono::high_resolution_clock::now();
    if (gpuQueryStart != 0) {
        glQueryCounter(gpuQueryStart, GL_TIMESTAMP);
    }
}

void Renderer::EndFrame() {
    auto frameEnd = std::chrono::high_resolution_clock::now();
    frameTiming.cpuMs = std::chrono::duration<double, std::milli>(frameEnd - frameStart).count();

    if (gpuQueryEnd != 0 && gpuQueryStart != 0) {
        glQueryCounter(gpuQueryEnd, GL_TIMESTAMP);
        GLuint64 startTime = 0;
        GLuint64 endTime = 0;
        glGetQueryObjectui64v(gpuQueryStart, GL_QUERY_RESULT, &startTime);
        glGetQueryObjectui64v(gpuQueryEnd, GL_QUERY_RESULT, &endTime);
        if (endTime >= startTime) {
            frameTiming.gpuMs = static_cast<double>(endTime - startTime) / 1000000.0;
        }
    }

    stats.shaderSwitches = Shader::GetShaderSwitches();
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
    stats.shaderSwitches = 0;
    Shader::ResetUsageStats();
}

void Renderer::RegisterDrawCall(uint32_t vertices, uint32_t triangles, uint32_t instances) {
    stats.drawCalls += 1;
    stats.vertexCount += vertices * instances;
    stats.triangleCount += triangles * instances;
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

void Renderer::ApplyFog(Shader& shader) const {
    if (shader.HasUniform("uFogColor")) {
        shader.SetVec3("uFogColor", fog.color);
    }
    if (shader.HasUniform("uFogStart")) {
        shader.SetFloat("uFogStart", fog.start);
    }
    if (shader.HasUniform("uFogEnd")) {
        shader.SetFloat("uFogEnd", fog.end);
    }
    if (shader.HasUniform("uFogDensity")) {
        shader.SetFloat("uFogDensity", fog.density);
    }
    if (shader.HasUniform("uFogQuality")) {
        shader.SetInt("uFogQuality", static_cast<int>(fog.quality));
    }
}

void Renderer::ApplyTonemap(Shader& shader) const {
    if (shader.HasUniform("uTonemapEnabled")) {
        shader.SetInt("uTonemapEnabled", tonemap.enabled ? 1 : 0);
    }
    if (shader.HasUniform("uExposure")) {
        shader.SetFloat("uExposure", tonemap.exposure);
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