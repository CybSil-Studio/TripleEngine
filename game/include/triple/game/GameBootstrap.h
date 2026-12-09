#pragma once

#include <string_view>
#include <cstdint>
#include <memory>

#include <triple/core/base/Engine.h>

#include "triple/game/GameRuntime.h"

namespace triple::game
{
    class GameBootstrap
    {
    public:
        GameBootstrap();
        ~GameBootstrap() = default;

    public:
        int run(std::string_view title, uint16_t w, uint16_t h)
        {
            return static_cast<int>(m_engine->run(title.data(), w, h));
        }

        core::Engine &engine()
        {
            return *m_engine;
        }

        GameRuntime &runtime()
        {
            return *m_runtime;
        }

    private:
        std::unique_ptr<GameRuntime> m_runtime;
        std::unique_ptr<core::Engine> m_engine;
    };
} // namespace triple::game
