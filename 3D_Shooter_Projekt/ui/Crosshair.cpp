#include "Crosshair.h"
#include "../graphics/Renderer.h"
#include "../graphics/shader.h"
#include "../loaders/AssetManager.h"
#include <glad/glad.h>
#include <vector>
#include <cmath>
#include <iostream>

Crosshair::Crosshair() {
   
    Initialize();
}

Crosshair::~Crosshair() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
}

void Crosshair::Initialize() {
    UpdateGeometry();
    std::cout << "Crosshair initialized" << std::endl;
}

void Crosshair::UpdateGeometry() {
    
    vertices.clear();

    
    switch (type) {
    case Type::CROSS:
        CreateCrossGeometry();
        break;
    case Type::DOT:
        CreateDotGeometry();
        break;
    case Type::CIRCLE:
        CreateCircleGeometry();
        break;
    case Type::T_SHAPE:
        CreateTShapeGeometry();
        break;
    }

    
    if (vao == 0) {
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
    }

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(float),
        (void*)0
    );

    glBindVertexArray(0);
}

void Crosshair::CreateCrossGeometry() {
   
    vertices = {
        -size,  0.0f,   
         size,  0.0f,   
         0.0f, -size,   
         0.0f,  size    
    };
}

void Crosshair::CreateDotGeometry() {
    
    float dotSize = size * 0.3f;
    vertices = {
        -dotSize, -dotSize,
         dotSize, -dotSize,
         dotSize,  dotSize,

         dotSize,  dotSize,
        -dotSize,  dotSize,
        -dotSize, -dotSize
    };
}

void Crosshair::CreateCircleGeometry() {
    
    const int segments = 16;
    const float radius = size * 0.5f;

    for (int i = 0; i < segments; i++) {
        float angle1 = 2.0f * 3.14159f * i / segments;
        float angle2 = 2.0f * 3.14159f * (i + 1) / segments;

        
        vertices.push_back(0.0f);
        vertices.push_back(0.0f);

        
        vertices.push_back(std::cos(angle1) * radius);
        vertices.push_back(std::sin(angle1) * radius);

        
        vertices.push_back(std::cos(angle2) * radius);
        vertices.push_back(std::sin(angle2) * radius);
    }
}

void Crosshair::CreateTShapeGeometry() {
   
    float halfSize = size * 0.5f;
    vertices = {
       
        0.0f, -size,
        0.0f,  0.0f,

        
        -halfSize, 0.0f,
         halfSize, 0.0f
    };
}

void Crosshair::Render(Renderer& renderer) {
    if (!isVisible || vao == 0) return;

   
    GLint prevProgram;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prevProgram);

    GLboolean prevDepthTest;
    glGetBooleanv(GL_DEPTH_TEST, &prevDepthTest);

    GLboolean prevCullFace;
    glGetBooleanv(GL_CULL_FACE, &prevCullFace);

    GLboolean prevBlend;
    glGetBooleanv(GL_BLEND, &prevBlend);

    
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    
    try {
       
        Shader* shader = AssetManager::GetShader("ui_solid");
        if (!shader) {
            shader = AssetManager::GetShader("phong"); 
        }

        if (!shader) {
            std::cout << "No shader available for crosshair!" << std::endl;
            return;
        }

        shader->Bind();

        
        shader->SetVec3("color", color);

        
        glLineWidth(thickness);

       
        glBindVertexArray(vao);

        int drawVertexCount = 0;
        int drawTriangleCount = 0;

        if (type == Type::DOT) {
            
            drawVertexCount = static_cast<int>(vertices.size() / 2);
            drawTriangleCount = drawVertexCount / 3;
            glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(drawVertexCount));
        }
        else if (type == Type::CIRCLE) {
            
            const int segments = 16;
            drawVertexCount = segments * 3;
            drawTriangleCount = segments;
            glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(drawVertexCount));
        }
        else {
            
            drawVertexCount = static_cast<int>(vertices.size() / 2);
            drawTriangleCount = 0;
            glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(drawVertexCount));
        }

        glBindVertexArray(0);

        if (drawVertexCount > 0) {
            renderer.RegisterDrawCall(static_cast<uint32_t>(drawVertexCount),
                static_cast<uint32_t>(drawTriangleCount));
        }

    }
    catch (const std::exception& e) {
        std::cout << "Crosshair shader error: " << e.what() << std::endl;
    }

    
    if (prevDepthTest) glEnable(GL_DEPTH_TEST);
    if (prevCullFace) {
        glEnable(GL_CULL_FACE);
    } else {
        glDisable(GL_CULL_FACE);
    }
    if (prevBlend) {
        glEnable(GL_BLEND);
    } else {
        glDisable(GL_BLEND);
    }
    glUseProgram(prevProgram);
    Shader::SetActiveProgram(static_cast<unsigned int>(prevProgram));
}