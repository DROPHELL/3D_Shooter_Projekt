#pragma once
#include "Entity.h"
#include <memory>
#include <string>

class Texture;
class Renderer;

class SpookyManor : public Entity {
public:
    SpookyManor();
    ~SpookyManor() override;

    void Initialize();
    void Update(float deltaTime) override;
    void Render(Renderer& renderer) override;

    glm::vec3 GetHalfSize() const { return halfSize; }
    glm::vec3 GetBoundsCenterOffset() const { return boundsCenterOffset; }
    glm::vec3 GetBoundsSize() const { return boundsSize; }

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;
    int vertexCount = 0;

    std::shared_ptr<Texture> diffuseTexture;
    std::string modelPath = "Assets/Models/SpookyManor/Manor.obj";
    std::string mtlPath = "Assets/Models/SpookyManor/Manor.mtl";

    glm::vec3 halfSize = glm::vec3(1.0f);
    glm::vec3 boundsCenterOffset = glm::vec3(0.0f);
    glm::vec3 boundsSize = glm::vec3(1.0f);

    std::string ResolveDiffuseTexturePath() const;
};
