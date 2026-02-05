#include "ModelLoader.h"

#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cfloat>

#include <glad/glad.h>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

static void ParseFaceVertex(
    const std::string& token,
    int& pi, int& ti, int& ni
) {
    pi = ti = ni = -1;

    std::stringstream ss(token);
    std::string part;

   
    if (std::getline(ss, part, '/'))
        pi = std::stoi(part);

   
    if (std::getline(ss, part, '/')) {
        if (!part.empty())
            ti = std::stoi(part);
    }

   
    if (std::getline(ss, part, '/')) {
        if (!part.empty())
            ni = std::stoi(part);
    }
}

static void LoadOBJInternal(
    const std::string& path,
    unsigned int& vao,
    unsigned int& vbo,
    int& vertexCount,
    glm::vec3* outMinBounds,
    glm::vec3* outMaxBounds
) {
    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> uvs;
    std::vector<glm::vec3> normals;
    std::vector<Vertex> vertices;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "❌ Failed to open OBJ: " << path << std::endl;
        vao = 0;
        vbo = 0;
        vertexCount = 0;
        if (outMinBounds) *outMinBounds = glm::vec3(0.0f);
        if (outMaxBounds) *outMaxBounds = glm::vec3(0.0f);
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string type;
        ss >> type;

        if (type == "v") {
            glm::vec3 v;
            ss >> v.x >> v.y >> v.z;
            positions.push_back(v);
        }
        else if (type == "vt") {
            glm::vec2 uv;
            ss >> uv.x >> uv.y;
            uv.y = 1.0f - uv.y; 
            uvs.push_back(uv);
        }
        else if (type == "vn") {
            glm::vec3 n;
            ss >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (type == "f") {
            std::vector<std::string> face;
            std::string token;

            while (ss >> token)
                face.push_back(token);

            if (face.size() < 3)
                continue;

         
            for (size_t i = 1; i + 1 < face.size(); ++i) {
                std::string tri[3] = {
                    face[0],
                    face[i],
                    face[i + 1]
                };

                int pi[3];
                int ti[3];
                int ni[3];

                for (int k = 0; k < 3; ++k) {
                    ParseFaceVertex(tri[k], pi[k], ti[k], ni[k]);
                }

                bool validFace = true;
                for (int k = 0; k < 3; ++k) {
                    if (pi[k] <= 0 || pi[k] > static_cast<int>(positions.size())) {
                        validFace = false;
                        break;
                    }
                }
                if (!validFace) {
                    continue;
                }

                glm::vec3 v0 = positions[pi[0] - 1];
                glm::vec3 v1 = positions[pi[1] - 1];
                glm::vec3 v2 = positions[pi[2] - 1];
                glm::vec3 faceNormal = glm::normalize(glm::cross(v1 - v0, v2 - v0));

                for (int k = 0; k < 3; ++k) {
                    Vertex v{};
                    v.pos = positions[pi[k] - 1];

                    if (ti[k] > 0 && ti[k] <= (int)uvs.size())
                        v.uv = uvs[ti[k] - 1];
                    else
                        v.uv = { 0.0f, 0.0f };

                    v.normal = faceNormal;

                    vertices.push_back(v);
                }
            }
        }
    }

    if (vertices.empty()) {
        std::cerr << "❌ OBJ has no valid geometry: " << path << std::endl;
        vao = 0;
        vbo = 0;
        vertexCount = 0;
        if (outMinBounds) *outMinBounds = glm::vec3(0.0f);
        if (outMaxBounds) *outMaxBounds = glm::vec3(0.0f);
        return;
    }

    glm::vec3 minBounds(FLT_MAX);
    glm::vec3 maxBounds(-FLT_MAX);
    for (const auto& v : vertices) {
        minBounds = glm::min(minBounds, v.pos);
        maxBounds = glm::max(maxBounds, v.pos);
    }

    glm::vec3 size = maxBounds - minBounds;
    if (size.x < 0.05f || size.y < 0.05f || size.z < 0.05f || vertices.size() < 50) {
        std::cout << "Skipping flat/degenerate mesh: " << path
            << " vertices: " << vertices.size() << std::endl;
        vao = 0;
        vbo = 0;
        vertexCount = 0;
        if (outMinBounds) *outMinBounds = glm::vec3(0.0f);
        if (outMaxBounds) *outMaxBounds = glm::vec3(0.0f);
        return;
    }

    vertexCount = (int)vertices.size();
    std::cout << "OBJ loaded: " << path
        << " vertices: " << vertices.size()
        << " vertexCount: " << vertexCount << std::endl;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0); 
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, pos)
    );

    glEnableVertexAttribArray(1); 
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );

    glEnableVertexAttribArray(2); 
    glVertexAttribPointer(
        2, 2, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, uv)
    );

    glBindVertexArray(0);

    if (outMinBounds) {
        *outMinBounds = minBounds;
    }
    if (outMaxBounds) {
        *outMaxBounds = maxBounds;
    }
}

void ModelLoader::LoadOBJ(
    const std::string& path,
    unsigned int& vao,
    unsigned int& vbo,
    int& vertexCount
) {
    LoadOBJInternal(path, vao, vbo, vertexCount, nullptr, nullptr);
}

void ModelLoader::LoadOBJWithBounds(
    const std::string& path,
    unsigned int& vao,
    unsigned int& vbo,
    int& vertexCount,
    glm::vec3& outMinBounds,
    glm::vec3& outMaxBounds
) {
    LoadOBJInternal(path, vao, vbo, vertexCount, &outMinBounds, &outMaxBounds);
}