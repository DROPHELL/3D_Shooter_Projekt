#pragma once
#include <glm/glm.hpp>

class Camera {
public:
   
    Camera(const glm::vec3& startPos = glm::vec3(0.0f, 1.8f, 3.0f));

    
    void Update(float dt);

   
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetWeaponViewMatrix() const;

  
    glm::vec3 GetPosition() const { return position; }
    glm::vec3 GetFront() const { return front; }
    glm::vec3 GetRight() const { return right; }
    glm::vec3 GetUp() const { return up; }
    float GetYaw() const { return yaw; }
    float GetPitch() const { return pitch; }

    
    void SetMovementSpeed(float newSpeed) { speed = newSpeed; }
    void SetMouseSensitivity(float newSensitivity) { sensitivity = newSensitivity; }
    void SetPosition(const glm::vec3& newPos) { position = newPos; }
    void SetRotation(float newYaw, float newPitch);
    void SetFOV(float newFov) { fov = newFov; }
    void SetNearPlane(float newNear) { nearPlane = newNear; }
    void SetFarPlane(float newFar) { farPlane = newFar; }

    float GetFOV() const { return fov; }
    float GetNearPlane() const { return nearPlane; }
    float GetFarPlane() const { return farPlane; }

    
    void ProcessKeyboard(int direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

    void UpdateWalkBob(bool isMoving, float deltaTime);

    void UpdateSway(float deltaTime);

    
    void AddRecoil(float pitchDelta, float yawDelta);

   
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

    
    float yaw = -90.0f;
    float pitch = 0.0f;

    
    float speed = 5.0f;
    float sensitivity = 0.1f;
    float fov = 75.0f;
    float nearPlane = 0.1f;
    float farPlane = 500.0f;

    
    bool firstMouse = true;
    float lastX = 640.0f;
    float lastY = 360.0f;

    
    float bobTimer = 0.0f;
    glm::vec3 bobOffset = glm::vec3(0.0f);
    float bobAmount = 0.035f;
    float bobSpeed = 10.0f;
    float bobHorizontalAmount = 0.015f;

    glm::vec3 swayOffset = glm::vec3(0.0f);
    glm::vec3 swayTarget = glm::vec3(0.0f);
    float swayAmount = 0.0025f;
    float swayReturnSpeed = 8.0f;

    
    glm::vec3 weaponOffset = glm::vec3(0.3f, -0.2f, -0.5f);
};