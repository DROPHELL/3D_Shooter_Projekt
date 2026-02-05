#pragma once
#include "Entity.h"
#include <memory>
#include <string>
#include <glm/glm.hpp>

class Renderer;
class Shader;
class Texture;
class Ground;

class Enemy : public Entity {
public:
    Enemy();
    ~Enemy() override;

    void Initialize();
    void Update(float deltaTime) override;
    void Render(Renderer& renderer) override;

    void SetModelPath(const std::string& path) { modelPath = path; }
    void SetTexturePath(const std::string& path) { texturePath = path; }
    void SetTarget(const Entity* entity) { target = entity; }
    void SetGround(const Ground* groundRef) { ground = groundRef; }
    void SetGroundOffset(float offset) { groundOffset = offset; }
    void SetMoveSpeed(float value) { moveSpeed = value; }
    void SetRadius(float value) { radius = value; }
    void SetVelocity(const glm::vec3& value) { velocity = value; }

    int GetHealth() const { return health; }
    float GetRadius() const { return radius; }
    glm::vec3 GetHitPosition() const { return GetPosition() + glm::vec3(0.0f, 1.0f, 0.0f); }
    bool IsAlive() const { return alive; }
    void SetAlive(bool value) { alive = value; }

    void TakeDamage(int amount);
    void takeDamage(int amount) { TakeDamage(amount); }
    void OnHit(const RaycastResult& hit) override;

private:
    const Entity* target = nullptr;
    const Ground* ground = nullptr;
    glm::vec3 velocity{ 0.0f };
    bool onGround = false;

    unsigned int vao = 0;
    unsigned int vbo = 0;
    int vertexCount = 0;

    std::shared_ptr<Texture> diffuseTexture;

    std::string modelPath;
    std::string texturePath;

    int health = 100;
    bool alive = true;
    float moveSpeed = 1.2f;
    float stopDistance = 1.5f;
    float groundOffset = 0.0f;
    float radius = 0.6f;
};
