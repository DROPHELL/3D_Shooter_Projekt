#include "camera.h"
#include "Input.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Camera::Camera(const glm::vec3& startPos)
    : position(startPos) {
    UpdateVectors();
}

void Camera::Update(float dt) {
    (void)dt;

    float xOffset = Input::GetMouseDeltaX();
    float yOffset = Input::GetMouseDeltaY();

    ProcessMouseMovement(xOffset, -yOffset);
}

void Camera::ProcessKeyboard(int direction, float deltaTime) {
    float velocity = speed * deltaTime;

    // Біг при Shift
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

    // Обмеження висоти
    if (position.y < 1.7f) position.y = 1.7f;
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // Обмеження кута нахилу
    if (constrainPitch) {
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }

    UpdateVectors();
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(
        position,
        position + front,
        up
    );
}

glm::mat4 Camera::GetWeaponViewMatrix() const {
    // Для зброї - зміщений FPS вид
    glm::vec3 weaponPosition = position +
        (right * weaponOffset.x) +
        (up * weaponOffset.y) +
        (front * weaponOffset.z);

    return glm::lookAt(
        weaponPosition,
        weaponPosition + front,
        up
    );
}

void Camera::UpdateVectors() {
    // Обчислюємо напрямок камери
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    front = glm::normalize(newFront);

    // Вектори право/верх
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