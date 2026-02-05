#include "Player.h"
#include "core/Input.h"
#include "entities/ground.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

Player::Player(Camera& cam)
    : camera(cam) {
    SetPosition({ 0.0f, 2.0f, 0.0f });
}

void Player::Update(float dt) {
    HandleMovement(dt);
    float headHeight = isCrouching ? crouchHeight : standingHeight;
    camera.SetPosition(GetPosition() + glm::vec3(0.0f, headHeight, 0.0f));
}

void Player::Render(Renderer& renderer) {
    (void)renderer;
}

void Player::HandleMovement(float dt) {
    glm::vec3 move(0.0f);

    if (Input::IsKeyPressed(GLFW_KEY_W)) move += camera.GetFront();
    if (Input::IsKeyPressed(GLFW_KEY_S)) move -= camera.GetFront();
    if (Input::IsKeyPressed(GLFW_KEY_A)) move -= camera.GetRight();
    if (Input::IsKeyPressed(GLFW_KEY_D)) move += camera.GetRight();

    bool sprintPressed = Input::IsKeyPressed(GLFW_KEY_LEFT_SHIFT);
    if (sprintPressed && !sprintKeyDown) {
        sprintToggled = !sprintToggled;
    }
    sprintKeyDown = sprintPressed;

    isCrouching = Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL);

    move.y = 0.0f;
    camera.UpdateWalkBob(glm::length(move) > 0.0f, dt);
    if (glm::length(move) > 0.0f) {
        move = glm::normalize(move);
    }

    if (Input::IsKeyPressed(GLFW_KEY_SPACE) && isGrounded) {
        yVelocity = jumpStrength;
        isGrounded = false;
    }

    yVelocity += gravity * dt;

    glm::vec3 pos = GetPosition();
    float moveSpeed = sprintToggled ? speed * sprintMultiplier : speed;
    pos += move * moveSpeed * dt;
    pos.y += yVelocity * dt;

    float groundHeight = 0.0f;
    if (ground) {
        groundHeight = ground->GetHeightAt(pos.x, pos.z);
    }

    if (pos.y <= groundHeight) {
        pos.y = groundHeight;
        yVelocity = 0.0f;
        isGrounded = true;
    }
    else {
        isGrounded = false;
    }

    SetPosition(pos);
}
