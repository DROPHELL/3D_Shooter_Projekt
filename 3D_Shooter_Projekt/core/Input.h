#pragma once
struct GLFWwindow;

class Input {
public:
    static void Init(GLFWwindow* win);

    // Keyboard
    static bool IsKeyPressed(int key);
    static bool IsKeyReleased(int key);

    // Mouse buttons
    static bool IsMouseButtonPressed(int button);
    static bool IsMouseButtonReleased(int button);

    // Mouse position (absolute coordinates)
    static float GetMouseX();
    static float GetMouseY();

    // Mouse delta (movement since last frame)
    static float GetMouseDeltaX();
    static float GetMouseDeltaY();

    // For FPS games - hide and lock cursor
    static void LockCursor(bool lock);

    // Update should be called once per frame
    static void Update();

private:
    static GLFWwindow* window;

    static double mouseX;
    static double mouseY;
    static double lastMouseX;
    static double lastMouseY;
    static double mouseDeltaX;
    static double mouseDeltaY;

    static bool cursorLocked;
};