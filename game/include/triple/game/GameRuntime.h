#pragma once

#include <memory>
#include <cstdint>

#include <triple/core/base/EngineContext.h>

#include "triple/game/ecs/Scene.h"
#include "triple/game/ecs/EntityFactory.h"

#include "triple/game/asset/AssetManager.h"
#include "triple/game/render/GpuResourceRegistry.h"

namespace triple::game
{
    class GameRuntime
    {
    public:
        GameRuntime(const GameRuntime &) = delete;
        GameRuntime &operator=(const GameRuntime &) = delete;

    public:
        void init(core::EngineContext context)
        {
            m_context = context;
        }

        void shutdown();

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

        EntityFactory &factory()
        {
            return m_entityFactory;
        }

        [[nodiscard]] const EntityFactory &factory() const
        {
            return m_entityFactory;
        }

    private:
        void load();
        void registerDefaultAssets();
        void configureRenderPipeline();

    private:
        core::EngineContext m_context;

        EntityFactory m_entityFactory;

        std::unique_ptr<AssetManager> m_assetManager;
        std::unique_ptr<GpuResourceRegistry> m_gpuRegistry;
        std::unique_ptr<Scene> m_scene;

    private:
        gfx::ViewHandle m_mainView;
    };
} // namespace triple::game
