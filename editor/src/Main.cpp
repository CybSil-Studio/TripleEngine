#include <memory>
#include <triple/core/base/Engine.h>
#include <triple/log/Logger.h>

#include <triple/game/GameLayer.h>
#include <triple/game/GameBootstrap.h>
#include <triple/game/GameRuntime.h>

#include "triple/editor/EditorLayer.h"
#include "triple/editor/UI/ImGuiLayer.h"

int main()
{
    triple::game::GameBootstrap bootstrap;

    triple::core::Engine &engine = bootstrap.engine();

    auto game = std::make_unique<triple::game::GameLayer>(bootstrap.runtime());
    auto editor = std::make_unique<triple::editor::EditorLayer>(game.get());
    auto imgui = std::make_unique<triple::editor::ImGuiLayer>(game.get(), &editor->sunLight, &editor->ambientColor,
                                                              &editor->loadedModels);

    editor->setImGuiLayer(imgui.get());

    engine.pushLayer(std::move(game));
    engine.pushLayer(std::move(editor));
    engine.pushOverlay(std::move(imgui));

    triple::core::Engine::ErrorCode code = engine.run("Triple Engine v(0.1.0-pre-alpha)", 1280, 720);

    return static_cast<int>(code);
}
