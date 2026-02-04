#pragma once
#include "Entity.h"
#include <memory>
#include <string>

class Texture;
class Renderer;

class Cottage : public Entity {
public:
    Cottage();
    ~Cottage() override;

    void Initialize();
    void Update(float deltaTime) override;
    void Render(Renderer& renderer) override;

    glm::vec3 GetHalfSize() const { return halfSize; }

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;
    int vertexCount = 0;

    std::shared_ptr<Texture> diffuseTexture;
    std::string modelPath = "Assets/Models/cottage/cottage.obj";
    std::string diffusePath = "Assets/Textures/cottage_textures/cottagediffuse.png";

    glm::vec3 halfSize = glm::vec3(3.0f, 2.5f, 3.0f);
};
