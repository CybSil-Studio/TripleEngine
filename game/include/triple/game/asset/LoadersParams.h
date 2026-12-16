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

    struct TextureLoadParams
    {
        std::string path;
    };

    struct MaterialLoadParams
    {
        std::string path;
    };
} // namespace triple::game
