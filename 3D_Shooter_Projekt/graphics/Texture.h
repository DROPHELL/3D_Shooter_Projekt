#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include <glad/glad.h>   
#include <glm/glm.hpp>
#include <memory>

class Texture {
public:

    Texture();
    Texture(const std::string& filepath, bool flipVertically = true, bool mipmaps = true);
    Texture(int width, int height, const glm::vec4& color = glm::vec4(1.0f)); // Color texture
    Texture(int width, int height, unsigned char* data, int channels = 4);
    ~Texture();

  
    void LoadFromFile(const std::string& filepath, bool flipVertically = true, bool mipmaps = true);
    void CreateColorTexture(const glm::vec4& color = glm::vec4(1.0f));
    void CreateEmpty(int width, int height, int internalFormat = GL_RGBA,
        int format = GL_RGBA, int type = GL_UNSIGNED_BYTE);

 
    void Bind(unsigned int slot = 0) const;
    void Unbind() const;


    void SetWrapMode(int wrapS, int wrapT);
    void SetFilterMode(int minFilter, int magFilter);
    void GenerateMipmaps();


    unsigned int GetID() const { return id; }
    int GetWidth() const { return width; }
    int GetHeight() const { return height; }
    int GetChannels() const { return channels; }
    bool IsValid() const { return id != 0; }


    enum Type {
        DIFFUSE,
        SPECULAR,
        NORMAL,
        HEIGHT,
        EMISSION,
        CUBEMAP
    };

    Type GetType() const { return type; }
    void SetType(Type newType) { type = newType; }

  
    static std::shared_ptr<Texture> CreateFromFile(const std::string& filepath,
        bool flipVertically = true, bool mipmaps = true);
    static std::shared_ptr<Texture> CreateColor(const glm::vec4& color);
    static std::shared_ptr<Texture> CreateEmpty(int width, int height);

private:
    unsigned int id = 0;
    int width = 0;
    int height = 0;
    int channels = 0;
    bool useMipmaps = true;
    Type type = DIFFUSE;
    std::string filepath;

  
    void SetupDefaultParameters();
    void LoadImageData(const std::string& filepath, bool flipVertically);
};