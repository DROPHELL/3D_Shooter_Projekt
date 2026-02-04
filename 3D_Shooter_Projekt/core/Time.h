#pragma once

class Time {
public:
    static void Update();
    static float DeltaTime();

private:
    static float lastTime;
    static float deltaTime;
    static bool initialized;
};