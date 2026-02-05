#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "scene/Transform.h"

class Renderer;
class Shader;
struct RaycastResult;

class Entity {
public:
    Entity();
    virtual ~Entity() = default;

   
    virtual void Update(float deltaTime) = 0;
    virtual void Render(Renderer& renderer) = 0;

    void SetPosition(const glm::vec3& pos);
    void SetRotation(const glm::vec3& rot);
    void SetScale(const glm::vec3& scl);

    glm::vec3 GetPosition() const;
    glm::vec3 GetRotation() const;
    glm::vec3 GetScale() const;

  
    glm::mat4 GetModelMatrix() const;

    Transform& GetTransform() { return transform; }
    const Transform& GetTransform() const { return transform; }

    virtual void OnHit(const RaycastResult& hit) { (void)hit; }

protected:
    Transform transform;
};