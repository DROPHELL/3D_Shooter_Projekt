#include "Window.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

Window::Window(int width, int height, const char* title) {
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW");

    // Налаштування OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Створення вікна
    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    // Зберігаємо розміри
    this->width = width;
    this->height = height;

    // Активація контексту
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // VSync ON
}

Window::~Window() {
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }

    glfwTerminate();
}

bool Window::ShouldClose() const {
    return glfwWindowShouldClose(window);
}

void Window::PollEvents() {
    glfwPollEvents();
}

void Window::SwapBuffers() {
    glfwSwapBuffers(window);
}

void Window::SetTitle(const std::string& title) {
    if (window) {
        glfwSetWindowTitle(window, title.c_str());
    }
}

GLFWwindow* Window::GetNativeWindow() const {
    return window;
}

void Window::Close() {
    if (window) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

int Window::GetWidth() const {
    return width;
}

int Window::GetHeight() const {
    return height;
}