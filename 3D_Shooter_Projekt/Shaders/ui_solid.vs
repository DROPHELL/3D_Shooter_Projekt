#version 330 core
layout(location = 0) in vec2 aPos;

void main() {
    // Проста 2D трансформація
    gl_Position = vec4(aPos, 0.0, 1.0);
}