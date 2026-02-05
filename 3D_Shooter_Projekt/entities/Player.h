#pragma once
#include "Entity.h"
#include "core/camera.h"

class Renderer;

class Player : public Entity {
public:
    explicit Player(Camera& cam);

    void Update(float dt) override;
    void Render(Renderer& renderer) override;
    void SetGround(const class Ground* groundRef) { ground = groundRef; }

private:
    Camera& camera;
    const class Ground* ground = nullptr;

    float speed = 6.0f;
    float gravity = -20.0f;
    float jumpStrength = 7.5f;
    float yVelocity = 0.0f;
    bool isGrounded = false;
    bool isCrouching = false;
    bool sprintToggled = false;
    bool sprintKeyDown = false;
    float standingHeight = 1.7f;
    float crouchHeight = 1.1f;
    float sprintMultiplier = 1.6f;

    void HandleMovement(float dt);
};
