#pragma once

#include <entt/entt.hpp>

#include "entt/entity/fwd.hpp"
#include "triple/game/asset/Model.h"

#include "TransformComponent.h"
#include "triple/game/ecs/CameraComponent.h"

namespace triple::game
{
    class AssetManager;

    class EntityFactory
    {
    public:
        EntityFactory(entt::registry &registry, AssetManager &assetManager)
            : m_registry(registry), m_assetManager(assetManager)
        {
        }

        entt::entity createMeshEntity(TypedAssetID<Model> model, TransformComponent transform = {});
        entt::entity createCamera(CameraComponent camera = {}, TransformComponent transform = {});

    private:
        entt::registry &m_registry;
        AssetManager &m_assetManager;
    };
} // namespace triple::game
