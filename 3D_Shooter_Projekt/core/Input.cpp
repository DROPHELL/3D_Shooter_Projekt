#include "Input.h"
#include <GLFW/glfw3.h>

GLFWwindow* Input::window = nullptr;

double Input::mouseX = 0.0;
double Input::mouseY = 0.0;
double Input::lastMouseX = 0.0;
double Input::lastMouseY = 0.0;
double Input::mouseDeltaX = 0.0;
double Input::mouseDeltaY = 0.0;
bool Input::cursorLocked = true;

void Input::Init(GLFWwindow* win) {
    window = win;

    // Отримуємо початкову позицію миші
    glfwGetCursorPos(window, &mouseX, &mouseY);
    lastMouseX = mouseX;
    lastMouseY = mouseY;

    // Приховуємо курсор для FPS гри
    if (cursorLocked) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
}

void Input::Update() {
    if (!window) return;

    // Зберігаємо попередню позицію
    lastMouseX = mouseX;
    lastMouseY = mouseY;

    // Отримуємо нову позицію
    glfwGetCursorPos(window, &mouseX, &mouseY);

    // Обчислюємо дельту руху
    mouseDeltaX = mouseX - lastMouseX;
    mouseDeltaY = mouseY - lastMouseY;

    // Обнуляємо дельту якщо курсор не заблокований
    if (!cursorLocked) {
        mouseDeltaX = 0.0;
        mouseDeltaY = 0.0;
    }
}

bool Input::IsKeyPressed(int key) {
    if (!window) return false;
    return glfwGetKey(window, key) == GLFW_PRESS;
}

bool Input::IsKeyReleased(int key) {
    if (!window) return false;
    return glfwGetKey(window, key) == GLFW_RELEASE;
}

bool Input::IsMouseButtonPressed(int button) {
    if (!window) return false;
    return glfwGetMouseButton(window, button) == GLFW_PRESS;
}

bool Input::IsMouseButtonReleased(int button) {
    if (!window) return false;
    return glfwGetMouseButton(window, button) == GLFW_RELEASE;
}

float Input::GetMouseX() {
    return (float)mouseX;
}

float Input::GetMouseY() {
    return (float)mouseY;
}

float Input::GetMouseDeltaX() {
    return (float)mouseDeltaX;
}

float Input::GetMouseDeltaY() {
    return (float)mouseDeltaY;
}

void Input::LockCursor(bool lock) {
    if (!window) return;

    cursorLocked = lock;
    if (lock) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}