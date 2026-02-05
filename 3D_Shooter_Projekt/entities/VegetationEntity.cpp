#include "VegetationEntity.h"
#include <glad/glad.h>
#include <iostream>
#include <random>
#include <cmath>

#include "graphics/shader.h"
#include "graphics/Texture.h"
#include "loaders/AssetManager.h"
#include "graphics/Renderer.h"


VegetationEntity::VegetationEntity(const std::string& texturePath)
    : texturePath(texturePath) {
    Initialize();
}

VegetationEntity::~VegetationEntity() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (instanceVBO != 0) glDeleteBuffers(1, &instanceVBO);
    if (lowLodVao != 0) glDeleteVertexArrays(1, &lowLodVao);
    if (lowLodVbo != 0) glDeleteBuffers(1, &lowLodVbo);
}

void VegetationEntity::Initialize() {
   
    std::vector<float> vertices = {
      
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

  
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);

   
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);

  
  
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(3 * sizeof(float)));

   
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(5 * sizeof(float)));

  
    try {
        texture = std::make_shared<Texture>(texturePath, true);
        std::cout << "Vegetation texture loaded: " << texturePath << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Failed to load vegetation texture: " << e.what() << std::endl;
        
    }

    vertexCount = static_cast<int>(vertices.size() / 8);

    std::vector<float> lowVertices = {
        -0.5f, 0.0f, 0.0f,   0.0f, 0.0f,             0.0f, 0.0f, 1.0f,
         0.5f, 0.0f, 0.0f,   1.0f, 0.0f,             0.0f, 0.0f, 1.0f,
         0.5f, 1.0f, 0.0f,   1.0f, 1.0f,             0.0f, 0.0f, 1.0f,

         0.5f, 1.0f, 0.0f,   1.0f, 1.0f,             0.0f, 0.0f, 1.0f,
        -0.5f, 1.0f, 0.0f,   0.0f, 1.0f,             0.0f, 0.0f, 1.0f,
        -0.5f, 0.0f, 0.0f,   0.0f, 0.0f,             0.0f, 0.0f, 1.0f
    };

    lowVertexCount = static_cast<int>(lowVertices.size() / 8);
    glGenVertexArrays(1, &lowLodVao);
    glGenBuffers(1, &lowLodVbo);

    glBindVertexArray(lowLodVao);
    glBindBuffer(GL_ARRAY_BUFFER, lowLodVbo);
    glBufferData(GL_ARRAY_BUFFER, lowVertices.size() * sizeof(float),
        lowVertices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(5 * sizeof(float)));

    glBindVertexArray(0);

    
    instanceCount = 1;
    glGenBuffers(1, &instanceVBO);

  
    windTime = 0.0f;
    windStrength = 1.0f;
    windSpeed = 1.5f; 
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

   
    windTime += deltaTime * windSpeed;

    
    if (windTime > 1000.0f) {
        windTime = fmod(windTime, 1000.0f);
    }

    
    float baseWind = sin(windTime) * windStrength;
    float noise = sin(windTime * 1.7f) * 0.3f * windStrength;

    currentWindEffect = baseWind + noise;

   
}

void VegetationEntity::Render(Renderer& renderer) {
   
    Shader* shader = AssetManager::GetShader("vegetation");
    if (!shader) {
        shader = AssetManager::GetShader("phong");  
    }

    if (!shader) {
        std::cerr << "Vegetation shader not found!" << std::endl;
        return;
    }

    float distanceToCamera = glm::length(GetPosition() - renderer.GetCameraPosition());
    if (distanceToCamera > 120.0f) {
        return;
    }

    const bool useLowLod = distanceToCamera > 80.0f;
    const int drawVertexCount = useLowLod ? lowVertexCount : vertexCount;
    const unsigned int drawVao = useLowLod ? lowLodVao : vao;

    shader->Use();

    
    shader->SetMat4("model", GetModelMatrix());
    shader->SetMat4("view", renderer.GetView());
    shader->SetMat4("projection", renderer.GetProjection());
    shader->SetVec3("viewPos", renderer.GetCameraPosition());
    shader->SetVec3("lightDir", glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f)));
    renderer.ApplyFog(*shader);
    renderer.ApplyTonemap(*shader);

   
    shader->SetFloat("windTime", windTime);
    shader->SetFloat("windStrength", useWindEffect ? currentWindEffect : 0.0f);
    shader->SetInt("billboardType", billboardType);

  
    if (texture) {
        texture->Bind(0);
        shader->SetInt("diffuseMap", 0);
    }

    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  
    glDisable(GL_CULL_FACE);

    
    glBindVertexArray(drawVao);
    glDrawArraysInstanced(GL_TRIANGLES, 0, drawVertexCount, instanceCount);
    glBindVertexArray(0);

    renderer.RegisterDrawCall(static_cast<uint32_t>(drawVertexCount),
        static_cast<uint32_t>(drawVertexCount / 3), static_cast<uint32_t>(instanceCount));

   
    glEnable(GL_CULL_FACE);
    glDisable(GL_BLEND);
}