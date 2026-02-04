#version 330 core
out vec4 FragColor;

uniform vec3 color = vec3(1.0, 1.0, 1.0); // Білий за замовчуванням

void main() {
    FragColor = vec4(color, 1.0); // Повністю непрозорий
}