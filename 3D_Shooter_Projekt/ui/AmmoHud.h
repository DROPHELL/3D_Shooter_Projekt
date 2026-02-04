#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

#include "loaders/AssetManager.h"
#include "graphics/Shader.h"

class Renderer;

class AmmoHud {
public:
    AmmoHud() = default;
    ~AmmoHud() {
        if (vao != 0) glDeleteVertexArrays(1, &vao);
        if (vbo != 0) glDeleteBuffers(1, &vbo);
    }

    void Initialize() {
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);

        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glBindVertexArray(0);
    }

    void Render(Renderer& renderer, int currentAmmo, int magazineSize);

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;

    void AppendQuad(std::vector<float>& verts, float x, float y, float w, float h) {
        verts.insert(verts.end(), {
            x, y,
            x + w, y,
            x + w, y + h,
            x + w, y + h,
            x, y + h,
            x, y
        });
    }

    void AppendSegment(std::vector<float>& verts, float x, float y, float w, float h, int segment) {
        const float t = w * 0.18f;
        switch (segment) {
        case 0: AppendQuad(verts, x + t, y + h - t, w - 2 * t, t); break; // top
        case 1: AppendQuad(verts, x + w - t, y + h * 0.5f, t, h * 0.5f - t); break; // upper right
        case 2: AppendQuad(verts, x + w - t, y + t, t, h * 0.5f - t); break; // lower right
        case 3: AppendQuad(verts, x + t, y, w - 2 * t, t); break; // bottom
        case 4: AppendQuad(verts, x, y + t, t, h * 0.5f - t); break; // lower left
        case 5: AppendQuad(verts, x, y + h * 0.5f, t, h * 0.5f - t); break; // upper left
        case 6: AppendQuad(verts, x + t, y + h * 0.5f - t * 0.5f, w - 2 * t, t); break; // middle
        }
    }

    void AppendDigit(std::vector<float>& verts, float x, float y, float w, float h, int digit) {
        static const bool segments[10][7] = {
            { true,  true,  true,  true,  true,  true,  false },
            { false, true,  true,  false, false, false, false },
            { true,  true,  false, true,  true,  false, true  },
            { true,  true,  true,  true,  false, false, true  },
            { false, true,  true,  false, false, true,  true  },
            { true,  false, true,  true,  false, true,  true  },
            { true,  false, true,  true,  true,  true,  true  },
            { true,  true,  true,  false, false, false, false },
            { true,  true,  true,  true,  true,  true,  true  },
            { true,  true,  true,  true,  false, true,  true  }
        };

        for (int i = 0; i < 7; ++i) {
            if (segments[digit][i]) {
                AppendSegment(verts, x, y, w, h, i);
            }
        }
    }

    void AppendSlash(std::vector<float>& verts, float x, float y, float w, float h) {
        float t = w * 0.15f;
        AppendQuad(verts, x + w * 0.2f, y + h * 0.1f, t, h * 0.8f);
    }
};

inline void AmmoHud::Render(Renderer& renderer, int currentAmmo, int magazineSize) {
    if (vao == 0) {
        Initialize();
    }

    Shader* shader = AssetManager::GetShader("ui_solid");
    if (!shader) {
        return;
    }

    std::string left = std::to_string(currentAmmo);
    std::string right = std::to_string(magazineSize);

    const float digitW = 0.03f;
    const float digitH = 0.06f;
    const float spacing = 0.008f;
    float startX = 0.95f - (left.size() + right.size() + 1) * (digitW + spacing);
    float startY = -0.9f;

    std::vector<float> verts;
    float x = startX;

    for (char ch : left) {
        AppendDigit(verts, x, startY, digitW, digitH, ch - '0');
        x += digitW + spacing;
    }

    AppendSlash(verts, x, startY, digitW * 0.6f, digitH);
    x += digitW * 0.6f + spacing;

    for (char ch : right) {
        AppendDigit(verts, x, startY, digitW, digitH, ch - '0');
        x += digitW + spacing;
    }

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_DYNAMIC_DRAW);

    GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_DEPTH_TEST);

    shader->Bind();
    shader->SetVec3("color", glm::vec3(1.0f));

    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(verts.size() / 2));
    glBindVertexArray(0);

    if (depthWasEnabled) {
        glEnable(GL_DEPTH_TEST);
    }
}
