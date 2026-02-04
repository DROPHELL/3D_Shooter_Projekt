#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 2) in vec3 aNormal;

uniform mat4 model;
uniform mat4 projection;

out vec3 Normal;

void main()
{
    Normal = mat3(model) * aNormal;
    gl_Position = projection * vec4(model * vec4(aPos, 1.0));
}
