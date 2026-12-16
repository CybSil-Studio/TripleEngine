#pragma once

#include <cstdint>

#include "triple/gfx/GfxTypes.h"

namespace triple::gfx::contract
{
    struct Attribute
    {
        const char *name;
        VertexAttribType type;
        uint32_t location;
    };

    namespace mesh
    {
        inline constexpr Attribute kPosition{"aPosition", VertexAttribType::Vec3, 0};
        inline constexpr Attribute kNormal{"aNormal", VertexAttribType::Vec3, 1};
        inline constexpr Attribute kTangent{"aTangent", VertexAttribType::Vec3, 2};
        inline constexpr Attribute kBitangent{"aBitangent", VertexAttribType::Vec3, 3};
        inline constexpr Attribute kUV{"aUV", VertexAttribType::Vec2, 4};
    } // namespace mesh

    namespace screen
    {
        inline constexpr Attribute kPosition{"aPosition", VertexAttribType::Vec2, 0};
        inline constexpr Attribute kUV{"aUV", VertexAttribType::Vec2, 1};
    } // namespace screen

    namespace uniform
    {
        inline constexpr const char *kModel = "uModel";
        inline constexpr const char *kView = "uView";
        inline constexpr const char *kProjection = "uProjection";
        inline constexpr const char *kTime = "uTime";
        inline constexpr const char *kResolution = "uResolution";
    } // namespace uniform

    inline constexpr uint32_t kMaterialBinding = 0;

} // namespace triple::gfx::contract
