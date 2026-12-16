#pragma once

#include <string>

namespace triple::game
{
    template <typename T>
    struct LoadParamsOf;

    struct ModelLoadParams
    {
        std::string path;
    };

    struct ShaderLoadParams
    {
        std::string vertexPath;
        std::string fragmentPath;
        std::string descriptorPath; // пусто = без JSON, requireDescriptor больше не нужен
    };

    inline ShaderLoadParams surfaceShader(const std::string &base)
    {
        return {"assets/shaders/engine/mesh.vert", base + ".frag", base + ".shader.json"};
    }

    inline ShaderLoadParams fullscreenShader(const std::string &base)
    {
        return {"assets/shaders/engine/fullscreen.vert", base + ".frag", ""};
    }

    struct TextureLoadParams
    {
        std::string path;
    };

    struct MaterialLoadParams
    {
        std::string path;
    };
} // namespace triple::game
