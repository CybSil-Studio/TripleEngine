#pragma once

#include <entt/entt.hpp>
#include "entt/entity/fwd.hpp"

namespace triple::game
{
    class AssetManager;

    class Scene
    {
    public:
        void onUpdate(float dt);

        entt::registry &registry()
        {
            return m_registry;
        }

    public:
        [[nodiscard]] entt::entity create()
        {
            return m_registry.create();
        }

        template <typename T, typename... Args> T &add(entt::entity e, Args &&...args)
        {
            return m_registry.emplace_or_replace<T>(e, std::forward<Args>(args)...);
        }

        template <typename T> [[nodiscard]] T &get(entt::entity e)
        {
            return m_registry.get<T>(e);
        }

        template <typename T> [[nodiscard]] T *tryGet(entt::entity e)
        {
            return m_registry.try_get<T>(e);
        }

        template <class T> [[nodiscard]] bool has(entt::entity e) const
        {
            return m_registry.all_of<T>(e);
        }

        template <typename T> void remove(entt::entity e)
        {
            m_registry.remove<T>(e);
        }

    private:
        entt::registry m_registry;
        entt::entity m_camera;

        AssetManager *m_assets;
    };
} // namespace triple::game
