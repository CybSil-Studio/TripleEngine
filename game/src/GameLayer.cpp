#include <triple/game/GameLayer.h>

#include <triple/log/Logger.h>

#include "triple/core/event/WindowResizeEvent.h"

namespace triple::game
{
    void GameLayer::onAttach(const core::EngineContext &ctx)
    {
    }

    void GameLayer::onDetach()
    {
    }

    void GameLayer::onUpdate(float dt)
    {
        m_rt.update(dt);
    }

    void GameLayer::onRender(float t)
    {
        m_rt.render(t);
    }

    void GameLayer::onEvent(core::Event &e)
    {
        if (e.getTypeID() == core::WindowResizeEvent::staticTypeID())
        {
            core::WindowResizeEvent &wre = static_cast<core::WindowResizeEvent &>(e);
            m_rt.onResize(wre.getWidth(), wre.getHeight());
        }
    }
} // namespace triple::game
