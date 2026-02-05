#pragma once
#include "Entity.h"
#include <glm/glm.hpp>

class Renderer;

class Bullet : public Entity {
public:
    Bullet(const glm::vec3& startPos, const glm::vec3& velocity);
    ~Bullet() override;

    void Update(float deltaTime) override;
    void Render(Renderer& renderer) override;

    bool IsAlive() const { return alive; }
    void Kill() { alive = false; }

private:
    static unsigned int sharedVao;
    static unsigned int sharedVbo;
    static unsigned int tracerVao;
    static unsigned int tracerVbo;
    static int sharedRefCount;

    glm::vec3 velocity;
    float lifetime = 2.0f;
    bool alive = true;
    float tracerLength = 1.2f;
};
