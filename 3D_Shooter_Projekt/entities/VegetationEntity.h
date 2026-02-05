#pragma once
#include "Entity.h"
#include <memory>
#include <string>
#include <glm/glm.hpp>

class Texture;

class VegetationEntity : public Entity {
public:
    VegetationEntity(const std::string& texturePath);
    ~VegetationEntity();

    void Initialize();
    void Update(float deltaTime) override;
    void Render(class Renderer& renderer) override;

   
    void SetWindEffect(bool enabled) { useWindEffect = enabled; }
    void SetWindStrength(float strength) { windStrength = strength; }
    void SetWindSpeed(float speed) { windSpeed = speed; } // Додано
    void SetBillboardType(int type) { billboardType = type; }

    
    void SetInstanceCount(int count) { instanceCount = count; }
    void SetInstancePositions(const std::vector<glm::vec3>& positions);

private:
    void UpdateWindEffect(float deltaTime);

   
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int instanceVBO = 0;
    unsigned int lowLodVao = 0;
    unsigned int lowLodVbo = 0;
    int instanceCount = 1;
    int vertexCount = 0;
    int lowVertexCount = 0;

 
    std::string texturePath;
    std::shared_ptr<Texture> texture;

 
    bool useWindEffect = true;
    float windTime = 0.0f;
    float windStrength = 1.0f;
    float windSpeed = 1.5f; 
    float currentWindEffect = 0.0f;
    int billboardType = 0;
};