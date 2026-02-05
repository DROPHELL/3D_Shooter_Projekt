#pragma once
struct GLFWwindow;

class Input {
public:
    static void Init(GLFWwindow* win);

    
    static bool IsKeyPressed(int key);
    static bool IsKeyReleased(int key);

    
    static bool IsMouseButtonPressed(int button);
    static bool IsMouseButtonReleased(int button);

    
    static float GetMouseX();
    static float GetMouseY();

    
    static float GetMouseDeltaX();
    static float GetMouseDeltaY();

    
    static void LockCursor(bool lock);

   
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