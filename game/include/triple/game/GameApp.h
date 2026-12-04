#pragma once

#include <string_view>
#include <cstdint>

#include <triple/core/base/Engine.h>

namespace triple::game
{
    class GameApp
    {
    public:
        GameApp()
        {
            m_engine.init();
        }

    public:
        int run(std::string_view title, uint16_t w, uint16_t h)
        {
            return static_cast<int>(m_engine.run(title.data(), w, h));
        }

        core::Engine &engine()
        {
            return m_engine;
        }

    private:
        core::Engine m_engine;
    };
} // namespace triple::game
