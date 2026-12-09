#include "triple/game/GameBootstrap.h"
#include "triple/core/base/Engine.h"
#include "triple/game/GameRuntime.h"
#include <memory>

namespace triple::game
{
    GameBootstrap::GameBootstrap()
        : m_runtime(std::make_unique<GameRuntime>()), m_engine(std::make_unique<core::Engine>())
    {
        m_engine->init();

        m_engine->setOnReady([this](core::EngineContext ctx) { m_runtime->init(ctx); });
        m_engine->setOnShutdown([this] { m_runtime->shutdown(); });
    }
} // namespace triple::game
