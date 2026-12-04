#include "triple/game/GameRuntime.h"

#include <triple/math/MathCommon.h>

#include <triple/log/Logger.h>

#include <triple/core/event/WindowResizeEvent.h>

#include "triple/game/ecs/Scene.h"
#include "triple/game/ecs/TransformComponent.h"
#include "triple/game/ecs/CameraComponent.h"

#include "triple/game/render/RenderSystem.h"

#include "triple/game/asset/Model.h"
#include "triple/game/asset/Texture.h"
#include "triple/game/asset/Shader.h"
#include "triple/game/asset/DefaultAssets.h"

#include "triple/game/asset/ModelLoader.h"
#include "triple/game/asset/TextureLoader.h"
#include "triple/game/asset/ShaderLoader.h"
#include "triple/game/asset/MaterialLoader.h"

namespace triple::game
{
    void GameRuntime::render(float time)
    {
        entt::registry &registry = scene().registry();

        auto &transform = registry.get<TransformComponent>(m_cameraEntity);
        auto &cameraComp = registry.get<CameraComponent>(m_cameraEntity);

        gfx::CameraData camera{cameraComp.viewMatrix, cameraComp.projectionMatrix, transform.position};

        gfx::ViewDesc viewDesc;
        viewDesc.camera = camera;
        viewDesc.target = m_context.renderer->getBackBufferTarget();
        viewDesc.viewport = {0, 0, static_cast<uint32_t>(m_context.window->getWidth()),
                             static_cast<uint32_t>(m_context.window->getHeight())};
        viewDesc.clearColor = {0.1f, 0.1f, 0.1f, 1.0f};
        viewDesc.clearDepth = true;
        m_context.renderer->updateView(m_mainView, viewDesc);

        RenderSystem::submitScene(registry, m_mainView, *m_context.frameArena, transform.position);
    }

    void GameRuntime::update(float dt)
    {
        scene().onUpdate(dt);
    }

    void GameRuntime::onResize(uint32_t width, uint32_t height)
    {
    }

    void GameRuntime::load()
    {
        m_assetManager = std::make_unique<AssetManager>(m_context.bus);
        m_scene = std::make_unique<Scene>(m_assetManager.get());
        m_gpuRegistry = std::make_unique<GpuResourceRegistry>(m_context.renderer, m_context.bus, m_assetManager.get());

        m_assetManager->registerLoader<Model>(std::make_unique<ModelLoader>(m_assetManager.get()));
        m_assetManager->registerLoader<Texture>(std::make_unique<TextureLoader>());
        m_assetManager->registerLoader<Shader>(std::make_unique<ShaderLoader>());
        m_assetManager->registerLoader<Material>(std::make_unique<MaterialLoader>(m_assetManager.get()));

        registerDefaultAssets();

        RenderSystem::setRegistry(m_gpuRegistry.get());
        RenderSystem::setRenderer(m_context.renderer);
        RenderSystem::setAssetManager(m_assetManager.get());

        configureRenderPipeline();
    }

    TypedAssetID<Texture> genSolidTexture(AssetManager &assetManager, const std::string &name, uint8_t r, uint8_t g,
                                          uint8_t b, uint8_t a)
    {
        Texture tex;
        tex.width = 1;
        tex.height = 1;
        tex.channels = 4;
        tex.pixels = {r, g, b, a};

        return assetManager.create<Texture>(name, std::move(tex));
    }

    void GameRuntime::registerDefaultAssets()
    {
        TypedAssetID<Texture> ad =
            genSolidTexture(*m_assetManager, std::string(kDefaultAlbedoTextureName), 255, 255, 255, 255);
        TypedAssetID<Texture> mtd =
            genSolidTexture(*m_assetManager, std::string(kDefaultMetallicTextureName), 0, 0, 0, 255);
        TypedAssetID<Texture> nd =
            genSolidTexture(*m_assetManager, std::string(kDefaultNormalTextureName), 128, 128, 255, 255);
        TypedAssetID<Texture> rd =
            genSolidTexture(*m_assetManager, std::string(kDefaultRoughnessTextureName), 255, 255, 255, 255);

        std::optional<TypedAssetID<Shader>> sd =
            m_assetManager->load<Shader>(std::string(kDefaultShaderName), ShaderLoadParams{"assets\\shaders\\default"});

        if (!ad.isValid() || !mtd.isValid() || !nd.isValid() || !rd.isValid() || !sd)
        {
            triple::log::Logger::moduleCritical("GameLayer",
                                                "The default resources were not loaded properly, and the program "
                                                "cannot continue working normally.");
            return; // TODO: currently just logs, should actually stop startup later
        }

        Material material;
        material.blendMode = MaterialBlendMode::Opaque;
        material.shader = *sd;
        material.params[kMetallicParam.data()] = {{0.1f}};
        material.params[kRoughnessParam.data()] = {{1.0f}};
        material.params[kAlbedoColorParam.data()] = {{1.0f, 1.0f, 1.0f, 1.0f}};

        material.textures[kAlbedoMapSlot.data()] = ad;
        material.textures[kMetallicMapSlot.data()] = mtd;
        material.textures[kNormalMapSlot.data()] = nd;
        material.textures[kRoughnessMapSlot.data()] = rd;

        m_assetManager->create<Material>(std::string(kDefaultMaterialName), material);
    }

    void GameRuntime::configureRenderPipeline()
    {
        gfx::ViewDesc viewDesc{};
        viewDesc.camera = {};
        viewDesc.target = m_context.renderer->getBackBufferTarget();
        viewDesc.viewport = {0, 0, static_cast<uint32_t>(m_context.window->getWidth()),
                             static_cast<uint32_t>(m_context.window->getHeight())};
        viewDesc.clearColor = {0.1f, 0.1f, 0.1f, 1.0f};
        viewDesc.clearDepth = true;

        m_mainView = m_context.renderer->createView(viewDesc);

        m_context.renderer->setViewOrder({m_mainView});
    }
} // namespace triple::game
