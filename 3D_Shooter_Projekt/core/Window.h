#pragma once
struct GLFWwindow;

class Window {
public:
    Window(int width, int height, const char* title);
    ~Window();

    bool ShouldClose() const;
    void PollEvents();
    void SwapBuffers();

    // Додано нові методи
    void Close();
    int GetWidth() const;
    int GetHeight() const;

    GLFWwindow* GetNativeWindow() const;

private:
    GLFWwindow* window = nullptr;
    int width = 0;
    int height = 0;
};