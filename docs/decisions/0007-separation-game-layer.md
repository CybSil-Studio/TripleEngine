# 0007: Separation of GameLayer into three parts

## Status
Accepted, implementation pending

## Context
It used to be that scene, asset, camera, render management was in the GameLayer.
It's bad because the logic is mixed.

## Decision
Each will perform its own logic.

I will split GameLayer into three parts: GameApp, GameRuntime and GameLayer.

Now GameRuntime will be responsible for scene, asset, camera and render management.
GameApp will reference Core and GameRuntime. Launch will happen from GameApp.
GameLayer will be just a wrapper, just like other layers.

## Reasons
- Runtime runs without window/Engine: unit tests, headless
- player.exe and editor.exe share the same runtime, differ only in layers
- Play/Pause is the editor's decision, not the runtime's

## Consequences
- Editor has modes (Edit/Play) and decides when to call update/render
- Risk: GameRuntime becomes a god-object; keep it an orchestrator over
  Scene/AssetManager/RenderSystem
- Migration: EditorLayer/ImGuiLayer switch from GameLayer* to GameRuntime&
