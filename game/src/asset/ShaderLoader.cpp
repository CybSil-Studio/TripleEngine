#include "triple/game/asset/ShaderLoader.h"

#include <fstream>
#include <optional>
#include <sstream>

#include <nlohmann/json.hpp>

#include <triple/log/Logger.h>

#include <triple/gfx/DrawCommand.h>
#include <triple/gfx/UniformAlignment.h>

#include "triple/game/code/ShaderPreprocessor.h"

namespace triple::game
{
    gfx::UniformType parseUniformType(const std::string &s)
    {
        if (s == "Float")
            return gfx::UniformType::Float;
        if (s == "Vec2")
            return gfx::UniformType::Vec2;
        if (s == "Vec3")
            return gfx::UniformType::Vec3;
        if (s == "Vec4")
            return gfx::UniformType::Vec4;
        if (s == "Mat4")
            return gfx::UniformType::Mat4;
        if (s == "Int")
            return gfx::UniformType::Int;

        triple::log::Logger::moduleError("ShaderLoader", "Unknown uniform type '{}'", s);
        return gfx::UniformType::Float;
    }

    bool parseUniforms(const nlohmann::json &json, Shader &shader)
    {
        if (!json.contains("uniforms"))
        {
            return true;
        }

        uint32_t offset = 0;
        for (const auto &u : json.at("uniforms"))
        {
            if (!u.contains("name") || !u.contains("type"))
            {
                triple::log::Logger::moduleError("ShaderLoader", "Uniform entry missing 'name' or 'type'");
                return false;
            }

            gfx::UniformParamDesc desc;
            desc.name = u.at("name").get<std::string>();
            desc.type = parseUniformType(u.at("type").get<std::string>());

            // TODO: std140 packing is GL-specific; Vulkan/HLSL backends need their own alignment
            // rule here.
            offset = gfx::alignStd140(desc.type, offset);
            desc.offset = offset;
            offset += gfx::sizeOfUniform(desc.type);

            shader.desc.uniforms.push_back(std::move(desc));
        }

        shader.desc.uniformBlockSize = gfx::alignStd140(gfx::UniformType::Vec4, offset); // whole block rounds up to 16
        return true;
    }

    bool parseTextureSlots(const nlohmann::json &json, Shader &shader)
    {
        if (!json.contains("textureSlots"))
        {
            return true;
        }

        for (const auto &t : json.at("textureSlots"))
        {
            if (!t.contains("name") || !t.contains("slot"))
            {
                triple::log::Logger::moduleError("ShaderLoader", "Texture slot entry missing 'name' or 'slot'");
                return false;
            }

            gfx::TextureSlotDesc desc;
            desc.name = t.at("name").get<std::string>();
            desc.slot = t.at("slot").get<uint32_t>();

            if (desc.slot >= gfx::kMaxTextureSlots)
            {
                triple::log::Logger::moduleError("ShaderLoader", "Texture slot '{}' exceeds kMaxTextureSlots",
                                                 desc.name);
                return false;
            }

            shader.desc.textureSlots.push_back(std::move(desc));
        }

        return true;
    }

    std::optional<Shader> ShaderLoader::load(const ShaderLoadParams &params)
    {
        std::ifstream vsFile(params.vertexPath);
        std::ifstream fsFile(params.fragmentPath);

        if (!vsFile.is_open())
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to open vertex shader '{}'", params.vertexPath);
            return std::nullopt;
        }
        if (!fsFile.is_open())
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to open fragment shader '{}'",
                                             params.fragmentPath);
            return std::nullopt;
        }

        std::stringstream vsStream, fsStream;
        vsStream << vsFile.rdbuf();
        fsStream << fsFile.rdbuf();

        ShaderPreprocessor preprocessor;

        std::filesystem::path many[] = {"assets/shaders/engine"};
        preprocessor.addIncludeDirs(many, 1);

        std::optional<std::string> vsProcessed = preprocessor.process(vsStream.view());
        std::optional<std::string> fsProcessed = preprocessor.process(fsStream.view());

        if (!vsProcessed)
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to postprocessing vertex shader {}",
                                             params.vertexPath);
            return std::nullopt;
        }
        if (!fsProcessed)
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to postprocessing fragment shader {}",
                                             params.fragmentPath);
            return std::nullopt;
        }

        Shader shader;
        shader.desc.vertexSource = vsProcessed.value();
        shader.desc.fragmentSource = fsProcessed.value();

        // Without a descriptor the shader has no material uniforms or texture slots.
        if (params.descriptorPath.empty())
        {
            return shader;
        }

        std::ifstream jsonFile(params.descriptorPath);
        if (!jsonFile.is_open())
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to open shader descriptor '{}'",
                                             params.descriptorPath);
            return std::nullopt;
        }

        nlohmann::json json;
        try
        {
            jsonFile >> json;
        }
        catch (const nlohmann::json::parse_error &e)
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to parse '{}': {}", params.descriptorPath,
                                             e.what());
            return std::nullopt;
        }

        if (!parseUniforms(json, shader) || !parseTextureSlots(json, shader))
        {
            triple::log::Logger::moduleError("ShaderLoader", "Failed to parse shader descriptor '{}'",
                                             params.descriptorPath);
            return std::nullopt;
        }

        return shader;
    }
} // namespace triple::game
