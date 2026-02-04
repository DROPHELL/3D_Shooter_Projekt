#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    // Додано конструктор зі значеннями за замовчуванням
    Camera(const glm::vec3& startPos = glm::vec3(0.0f, 1.8f, 3.0f));

    // Оновлення камери
    void Update(float dt);

    // Матриці
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetWeaponViewMatrix() const;

    // Геттери
    glm::vec3 GetPosition() const { return position; }
    glm::vec3 GetFront() const { return front; }
    glm::vec3 GetRight() const { return right; }
    glm::vec3 GetUp() const { return up; }

    // Сеттери для FPS контролю
    void SetMovementSpeed(float newSpeed) { speed = newSpeed; }
    void SetMouseSensitivity(float newSensitivity) { sensitivity = newSensitivity; }
    void SetPosition(const glm::vec3& newPos) { position = newPos; }

    // Для руху з клавіатури (FPS стиль)
    void ProcessKeyboard(int direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

    // Додавання віддачі
    void AddRecoil(float pitchDelta, float yawDelta);

    // Напрямки руху
    enum Movement {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        UP,
        DOWN
    };

private:
    void UpdateVectors();

private:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 right;
    glm::vec3 up;

    const glm::vec3 worldUp = { 0.0f, 1.0f, 0.0f };

    // Кути обертання
    float yaw = -90.0f;
    float pitch = 0.0f;

    // Налаштування
    float speed = 5.0f;
    float sensitivity = 0.1f;

    // Для обробки миші
    bool firstMouse = true;
    float lastX = 640.0f;
    float lastY = 360.0f;

    // Зсув для зброї (FPS вид)
    glm::vec3 weaponOffset = glm::vec3(0.3f, -0.2f, -0.5f);
};