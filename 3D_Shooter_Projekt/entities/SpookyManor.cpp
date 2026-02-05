#include "SpookyManor.h"
#include "graphics/Renderer.h"
#include "graphics/Shader.h"
#include "graphics/Texture.h"
#include "loaders/ModelLoader.h"
#include "loaders/AssetManager.h"
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>

SpookyManor::SpookyManor() = default;

SpookyManor::~SpookyManor() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
}

static std::string GetDirectoryPath(const std::string& path) {
    size_t slashPos = path.find_last_of("/\\");
    if (slashPos == std::string::npos) {
        return std::string();
    }
    return path.substr(0, slashPos + 1);
}

std::string SpookyManor::ResolveDiffuseTexturePath() const {
    std::ifstream file(mtlPath);
    if (!file.is_open()) {
        return std::string();
    }

    const std::string baseDir = GetDirectoryPath(mtlPath);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::stringstream ss(line);
        std::string keyword;
        ss >> keyword;
        if (keyword == "map_Kd") {
            std::string textureFile;
            ss >> textureFile;
            if (!textureFile.empty()) {
                return baseDir + textureFile;
            }
        }
    }

    return std::string();
}

void SpookyManor::Initialize() {
    glm::vec3 minBounds(0.0f);
    glm::vec3 maxBounds(0.0f);
    ModelLoader::LoadOBJWithBounds(modelPath, vao, vbo, vertexCount, minBounds, maxBounds);

    boundsSize = maxBounds - minBounds;
    halfSize = boundsSize * 0.5f;
    boundsCenterOffset = (minBounds + maxBounds) * 0.5f;

    std::string diffusePath = ResolveDiffuseTexturePath();
    if (!diffusePath.empty()) {
        try {
            diffuseTexture = std::make_shared<Texture>(diffusePath, true);
        }
        catch (const std::exception& e) {
            std::cout << "Error loading manor texture: " << e.what() << std::endl;
        }
    }
}

void SpookyManor::Update(float deltaTime) {
    (void)deltaTime;
}

void SpookyManor::Render(Renderer& renderer) {
    if (vao == 0 || vertexCount == 0) {
        return;
    }

    Shader* shader = AssetManager::GetShader("cottage");
    if (!shader) {
        return;
    }

    if (glm::length(GetPosition() - renderer.GetCameraPosition()) > 350.0f) {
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
