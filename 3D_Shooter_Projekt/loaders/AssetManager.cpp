#include "AssetManager.h"
#include "../graphics/shader.h"
#include "../graphics/Texture.h"
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <ctime>

// Для файлової системи
#if __cplusplus >= 201703L
#include <filesystem>
namespace fs = std::filesystem;
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

/* ================= STATIC STORAGE ================= */

bool AssetManager::initialized = false;
bool AssetManager::hotReloadEnabled = false;
std::unordered_map<std::string, std::unique_ptr<Shader>> AssetManager::shaders;
std::unordered_map<std::string, std::unique_ptr<Texture>> AssetManager::textures;
std::vector<AssetManager::FileWatcher> AssetManager::watchedFiles;

/* ================= INIT ================= */

void AssetManager::Init()
{
    if (initialized) {
        std::cout << "[AssetManager] Already initialized" << std::endl;
        return;
    }

    std::cout << "[AssetManager] Initializing..." << std::endl;

    /* ---------- SHADERS ---------- */

    try {
        LoadShader("ground", "Shaders/ground.vs", "Shaders/ground.fs");
        std::cout << "  Loaded shader: ground" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load ground shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("tree", "Shaders/tree.vs", "Shaders/tree.fs");
        std::cout << "  Loaded shader: tree" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load tree shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("vegetation", "Shaders/vegetation.vs", "Shaders/vegetation.fs");
        std::cout << "  Loaded shader: vegetation" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load vegetation shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("weapon", "Shaders/fps_weapon.vs", "Shaders/fps_weapon.fs");
        std::cout << "  Loaded shader: weapon" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load weapon shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("weapon_color", "Shaders/weapon_color.vs", "Shaders/weapon_color.fs");
        std::cout << "  Loaded shader: weapon_color" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load weapon_color shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("bullet_color", "Shaders/bullet_color.vs", "Shaders/bullet_color.fs");
        std::cout << "  Loaded shader: bullet_color" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load bullet_color shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("skybox", "Shaders/skybox.vs", "Shaders/skybox.fs");
        std::cout << "  Loaded shader: skybox" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load skybox shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("ui_solid", "Shaders/ui_solid.vs", "Shaders/ui_solid.fs");
        std::cout << "  Loaded shader: ui_solid" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load ui_solid shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("phong", "Shaders/phong.vs", "Shaders/phong.fs");
        std::cout << "  Loaded shader: phong" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load phong shader: " << e.what() << std::endl;
    }

    try {
        LoadShader("cottage", "Shaders/cottage.vs", "Shaders/cottage.fs");
        std::cout << "  Loaded shader: cottage" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load cottage shader: " << e.what() << std::endl;
    }

    /* ---------- TEXTURES ---------- */

    // Ground textures
    std::vector<std::pair<std::string, std::string>> groundTextures = {
        {"ground_blend", "Assets/Textures/ground/blendMap.png"},
        {"ground_dirt", "Assets/Textures/ground/dirt.png"},
        {"ground_grass", "Assets/Textures/ground/grass_base.png"},
        {"ground_path", "Assets/Textures/ground/path.png"},
        {"ground_mud", "Assets/Textures/ground/mud.png"}
        // {"ground_rock", "Assets/Textures/ground/rock.png"} // REMOVE or add file
    };

    for (const auto& [name, path] : groundTextures) {
        try {
            LoadTexture(name, path, true, true);
            std::cout << "  Loaded texture: " << name << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "  Failed to load texture " << name << ": " << e.what() << std::endl;
        }
    }

    // Vegetation textures
    std::vector<std::pair<std::string, std::string>> vegetationTextures = {
        {"grass_blades", "Assets/Textures/foliage/grass_blades.png"},
        {"grass_flowers", "Assets/Textures/foliage/grassFlowers.png"},
        {"fern", "Assets/Textures/foliage/fern.png"},
        {"flower", "Assets/Textures/foliage/flower.png"}
    };

    for (const auto& [name, path] : vegetationTextures) {
        try {
            LoadTexture(name, path, true, true);
            std::cout << "  Loaded texture: " << name << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "  Failed to load texture " << name << ": " << e.what() << std::endl;
        }
    }

    // Weapon textures
    /*
    try {
        LoadTexture("weapon_pistol", "Assets/Models/Weapons/Pistol/Pistol02.png", false, true);
        std::cout << "  Loaded texture: weapon_pistol" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "  Failed to load weapon texture: " << e.what() << std::endl;
    }
    */

    initialized = true;

    // Hot reload для шейдерів (тільки в debug)
#ifdef _DEBUG
    SetHotReloadEnabled(true);
#endif

    std::cout << "[AssetManager] Initialization complete" << std::endl;
    std::cout << "[AssetManager] Loaded " << shaders.size() << " shaders and "
        << textures.size() << " textures" << std::endl;
}

/* ================= CLEANUP ================= */

void AssetManager::Clear()
{
    std::cout << "[AssetManager] Clearing all assets..." << std::endl;

    watchedFiles.clear();
    shaders.clear();
    textures.clear();

    initialized = false;
    std::cout << "[AssetManager] All assets cleared" << std::endl;
}

/* ================= SHADER MANAGEMENT ================= */

void AssetManager::LoadShader(const std::string& name,
    const std::string& vertPath, const std::string& fragPath) {
    std::cout << "[AssetManager] Loading shader: " << name << std::endl;

    auto shader = std::make_unique<Shader>();
    shader->LoadFromFile(vertPath, fragPath);

    if (!shader->IsValid()) {
        std::cerr << "[AssetManager] Shader '" << name << "' is invalid. Skipping." << std::endl;
        return;
    }

    shaders[name] = std::move(shader);

    if (hotReloadEnabled) {
        WatchFile(vertPath);
        WatchFile(fragPath);
    }

    std::cout << "[AssetManager] Shader '" << name << "' loaded successfully" << std::endl;
}

Shader* AssetManager::GetShader(const std::string& name)
{
    auto it = shaders.find(name);
    if (it != shaders.end()) {
        return it->second.get();
    }
#ifdef _DEBUG
    std::cerr << "[AssetManager] Shader '" << name << "' not found!" << std::endl;
#endif
    return nullptr;
}

bool AssetManager::HasShader(const std::string& name)
{
    return shaders.find(name) != shaders.end();
}

/* ================= TEXTURE MANAGEMENT ================= */

void AssetManager::LoadTexture(const std::string& name, const std::string& path,
    bool flipUV, bool mipmaps)
{
    std::cout << "[AssetManager] Loading texture: " << name << std::endl;

    try {
        auto texture = std::make_unique<Texture>(path, flipUV, mipmaps);
        textures[name] = std::move(texture);

        // Додаємо до списку відстеження для hot reload
        if (hotReloadEnabled) {
            WatchFile(path);
        }

        std::cout << "[AssetManager] Texture '" << name << "' loaded successfully" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "[AssetManager] Failed to load texture '" << name << "': " << e.what() << std::endl;
        throw;
    }
}

Texture* AssetManager::GetTexture(const std::string& name)
{
    auto it = textures.find(name);
    if (it != textures.end()) {
        return it->second.get();
    }
#ifdef _DEBUG
    std::cerr << "[AssetManager] Texture '" << name << "' not found!" << std::endl;
#endif
    return nullptr;
}

bool AssetManager::HasTexture(const std::string& name)
{
    return textures.find(name) != textures.end();
}

/* ================= STATISTICS ================= */

AssetManager::Statistics AssetManager::GetStats()
{
    Statistics stats;
    stats.shaderCount = shaders.size();
    stats.textureCount = textures.size();
    stats.modelCount = 0; // Додайте, якщо є моделі
    stats.totalMemoryUsage = 0;

    // Приблизний розрахунок пам'яті для текстур (приклад)
    // Можна додати метод GetMemoryUsage() в клас Texture
    /*
    for (const auto& [name, texture] : textures) {
        // stats.totalMemoryUsage += texture->GetMemoryUsage();
    }
    */

    return stats;
}

/* ================= HOT RELOAD ================= */

void AssetManager::SetHotReloadEnabled(bool enabled)
{
    hotReloadEnabled = enabled;
    std::cout << "[AssetManager] Hot reload " << (enabled ? "enabled" : "disabled") << std::endl;
}

void AssetManager::WatchFile(const std::string& filePath)
{
    // Перевіряємо, чи вже відстежуємо цей файл
    for (const auto& watcher : watchedFiles) {
        if (watcher.filePath == filePath) {
            return;
        }
    }

    FileWatcher watcher;
    watcher.filePath = filePath;
    watcher.lastModified = GetFileModificationTime(filePath);

    watchedFiles.push_back(watcher);
    std::cout << "[AssetManager] Watching file: " << filePath << std::endl;
}

void AssetManager::Update()
{
    if (!hotReloadEnabled || watchedFiles.empty()) {
        return;
    }

    bool anyFileChanged = false;

    for (auto& watcher : watchedFiles) {
        std::time_t currentModified = GetFileModificationTime(watcher.filePath);

        if (currentModified > watcher.lastModified) {
            std::cout << "[AssetManager] File modified: " << watcher.filePath << std::endl;
            watcher.lastModified = currentModified;
            anyFileChanged = true;

            // Тут можна додати логіку перезавантаження ресурсу
            // Наприклад, знайти який шейдер використовує цей файл та перезавантажити його
        }
    }

    if (anyFileChanged) {
        std::cout << "[AssetManager] Some watched files changed. Consider reloading assets." << std::endl;
        // Тут можна викликати подію або callback для перезавантаження ресурсів
    }
}

void AssetManager::CheckForChanges()
{
    Update(); // Просто викликаємо існуючий метод Update
}

/* ================= UTILITY ================= */

std::time_t AssetManager::GetFileModificationTime(const std::string& path)
{
    try {
#if __cplusplus >= 201703L
        if (fs::exists(path)) {
            auto ftime = fs::last_write_time(path);
            auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
                ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
            return std::chrono::system_clock::to_time_t(sctp);
        }
#else
        struct stat result;
        if (stat(path.c_str(), &result) == 0) {
            return result.st_mtime;
        }
#endif
    }
    catch (const std::exception& e) {
        std::cerr << "[AssetManager] Error getting modification time for '" << path << "': " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "[AssetManager] Unknown error getting modification time for '" << path << "'" << std::endl;
    }
    return 0;
}

/* ================= DEBUG ================= */

void AssetManager::PrintLoadedAssets()
{
    std::cout << "=== LOADED ASSETS ===" << std::endl;

    std::cout << "Shaders (" << shaders.size() << "):" << std::endl;
    if (shaders.empty()) {
        std::cout << "  (none)" << std::endl;
    }
    else {
        for (const auto& [name, shader] : shaders) {
            std::cout << "  - " << name << std::endl;
        }
    }

    std::cout << "Textures (" << textures.size() << "):" << std::endl;
    if (textures.empty()) {
        std::cout << "  (none)" << std::endl;
    }
    else {
        for (const auto& [name, texture] : textures) {
            std::cout << "  - " << name << std::endl;
        }
    }

    Statistics stats = GetStats();
    std::cout << "Statistics:" << std::endl;
    std::cout << "  Total shaders: " << stats.shaderCount << std::endl;
    std::cout << "  Total textures: " << stats.textureCount << std::endl;
    std::cout << "  Total models: " << stats.modelCount << std::endl;
    std::cout << "  Memory usage: " << stats.totalMemoryUsage << " bytes" << std::endl;

    std::cout << "====================" << std::endl;
}