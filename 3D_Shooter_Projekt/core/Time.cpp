#include "Time.h"
#include <GLFW/glfw3.h>

float Time::lastTime = 0.0f;
float Time::deltaTime = 0.0f;
bool  Time::initialized = false;

void Time::Update() {
    float current = (float)glfwGetTime();

    if (!initialized) {
        lastTime = current;
        deltaTime = 0.0f;
        initialized = true;
        return;
    }

    deltaTime = current - lastTime;
    lastTime = current;
}

float Time::DeltaTime() {
    return deltaTime;
}