#include "camera.h"
#include "Input.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>

Camera::Camera(const glm::vec3& startPos)
    : position(startPos) {
    UpdateVectors();
}

void Camera::SetRotation(float newYaw, float newPitch) {
    yaw = newYaw;
    pitch = newPitch;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    UpdateVectors();
}

void Camera::Update(float dt) {
    float xOffset = Input::GetMouseDeltaX();
    float yOffset = Input::GetMouseDeltaY();

    ProcessMouseMovement(xOffset, -yOffset);
    UpdateSway(dt);
}

void Camera::ProcessKeyboard(int direction, float deltaTime) {
    float velocity = speed * deltaTime;

    
    if (Input::IsKeyPressed(GLFW_KEY_LEFT_SHIFT)) {
        velocity *= 1.8f;
    }

    switch (direction) {
    case FORWARD:
        position += front * velocity;
        break;
    case BACKWARD:
        position -= front * velocity;
        break;
    case LEFT:
        position -= right * velocity;
        break;
    case RIGHT:
        position += right * velocity;
        break;
    case UP:
        position.y += velocity;
        break;
    case DOWN:
        position.y -= velocity;
        break;
    }

    
    if (position.y < 1.7f) position.y = 1.7f;
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    
    if (constrainPitch) {
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }

    swayTarget.x = std::clamp(-xoffset * swayAmount, -0.02f, 0.02f);
    swayTarget.y = std::clamp(-yoffset * swayAmount, -0.02f, 0.02f);
    swayTarget.z = 0.0f;

    UpdateVectors();
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(
        position + bobOffset + swayOffset,
        position + bobOffset + swayOffset + front,
        up
    );
}

glm::mat4 Camera::GetWeaponViewMatrix() const {
    
    glm::vec3 weaponPosition = position +
        (right * weaponOffset.x) +
        (up * weaponOffset.y) +
        (front * weaponOffset.z);

    return glm::lookAt(
        weaponPosition + bobOffset + swayOffset,
        weaponPosition + bobOffset + swayOffset + front,
        up
    );
}

void Camera::UpdateWalkBob(bool isMoving, float deltaTime) {
    if (isMoving) {
        bobTimer += deltaTime * bobSpeed;
        bobOffset.y = std::sin(bobTimer) * bobAmount;
        bobOffset.x = std::cos(bobTimer * 0.5f) * bobHorizontalAmount;
    }
    else {
        bobTimer = 0.0f;
        float blend = std::min(1.0f, deltaTime * 10.0f);
        bobOffset = glm::mix(bobOffset, glm::vec3(0.0f), blend);
    }
}

void Camera::UpdateSway(float deltaTime) {
    float blend = std::min(1.0f, deltaTime * swayReturnSpeed);
    swayOffset = glm::mix(swayOffset, swayTarget, blend);
}

void Camera::UpdateVectors() {
    
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    front = glm::normalize(newFront);

   
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

void Camera::AddRecoil(float pitchDelta, float yawDelta) {
    pitch += pitchDelta;
    yaw += yawDelta;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    UpdateVectors();
}