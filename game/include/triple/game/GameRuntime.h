#pragma once

#include <memory>
#include <cstdint>

#include <triple/core/base/EngineContext.h>

#include "entt/entity/fwd.hpp"
#include "triple/game/ecs/Scene.h"
#include "triple/game/ecs/EntityFactory.h"

#include "triple/game/asset/AssetManager.h"
#include "triple/game/render/GpuResourceRegistry.h"
#include "triple/game/CameraSettings.h"

namespace triple::game
{
    class GameRuntime
    {
    public:
        GameRuntime() = default;

        GameRuntime(const GameRuntime &) = delete;
        GameRuntime &operator=(const GameRuntime &) = delete;

    public:
        CameraSettings cameraSettings;

    public:
        void init(core::EngineContext context)
        {
            m_context = context;
            load();
        }

        void shutdown()
        {
        }

    public:
        void render(float time);
        void update(float dt);
        void onResize(uint32_t width, uint32_t height);

    public:
        Scene &scene()
        {
            return *m_scene;
        }

        [[nodiscard]] const Scene &scene() const
        {
            return *m_scene;
        }

        AssetManager &assetManager()
        {
            return *m_assetManager;
        }

        [[nodiscard]] const AssetManager &assetManager() const
        {
            return *m_assetManager;
        }

        entt::entity camera()
        {
            return m_cameraEntity;
        }

    private:
        void cameraUpdate(float dt);
        void cameraInit();
        void load();
        void registerDefaultAssets();
        void configureRenderPipeline();
        void createFramebuffers(uint32_t width, uint32_t height);

    private:
        core::EngineContext m_context;

        std::unique_ptr<AssetManager> m_assetManager;
        std::unique_ptr<GpuResourceRegistry> m_gpuRegistry;
        std::unique_ptr<Scene> m_scene;

    private:
        gfx::GeometryHandle m_fullscreenQuad;

        gfx::RenderTargetHandle m_gbufferTarget;

        gfx::ViewHandle m_gbufferView;
        gfx::ViewHandle m_lightingView;
        gfx::ViewHandle m_transparentView;
        gfx::ViewHandle m_postProcessView;
        entt::entity m_cameraEntity;
    };
} // namespace triple::game
