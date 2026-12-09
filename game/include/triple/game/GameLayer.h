#pragma once

#include <triple/core/base/Layer.h>

#include "triple/game/GameRuntime.h"

namespace triple::game
{
    class GameLayer : public core::Layer
    {
    public:
        GameLayer(GameRuntime &rt) : m_rt(rt)
        {
        }

    public:
        CameraSettings cameraSettings;

    public:
        void onAttach(const core::EngineContext &ctx) override;
        void onDetach() override;
        void onUpdate(float dt) override;
        void onRender(float t) override;
        void onEvent(core::Event &e) override;

        [[nodiscard]] Scene *getActiveScene() const
        {
            return &m_rt.scene();
        }

        [[nodiscard]] entt::entity getActiveCamera() const
        {
            return m_rt.camera();
        }

        [[nodiscard]] AssetManager *getAssetManager() const
        {
            return &m_rt.assetManager();
        }

    private:
        GameRuntime &m_rt;
    };
} // namespace triple::game
