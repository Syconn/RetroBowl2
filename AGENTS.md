# AGENTS.md — RetroBowl2

Top-down football game (Retro Bowl clone). Single CMake executable, no libs/submodules/tests/CI.

## C++ Standard & Toolchain
- **Standard:** C++17 (`target_compile_features(main PRIVATE cxx_std_17)`); `CMAKE_CXX_SCAN_FOR_MODULES OFF` — do NOT enable C++20 modules.
- **Build system:** CMake ≥ 3.28, single root `CMakeLists.txt`, one executable target `main`.
- **Compilers:** GCC (WSL/Linux) and MSVC (CLion on Windows); `CMAKE_EXPORT_COMPILE_COMMANDS ON` (compile_commands.json generated).
- **Deps — all via FetchContent, no vcpkg/Conan:**
  - SFML 3.1.0 (git shallow, `SYSTEM`) → links `SFML::Graphics` only.
  - nlohmann/json 3.12.0 (release tarball) → `nlohmann_json::nlohmann_json`.
  - Dear ImGui v1.91.9b + imgui-sfml (master) → `ImGui-SFML::ImGui-SFML`; examples off, `IMGUI_SFML_FIND_SFML OFF`.
- First configure fetches all deps; subsequent builds reuse `_deps`. Never commit FetchContent output.

## Build & Test Commands
- Configure (out-of-source): `cmake -B build -S .`
- Build: `cmake --build build --config Debug` (MSVC needs config flag; single-config GCC/Make doesn't).
- Binary: `build/bin/main` (via `CMAKE_RUNTIME_OUTPUT_DIRECTORY`).
- CLion: uses `cmake-build-debug/` — never read or edit that dir (build artifacts).
- **No test suite, no ctest, no GoogleTest/Catch2.** Verify by building + running `build/bin/main` (needs SFML window; headless WSL may not render — build success is the main gate).
- Formatting: `clang-format --style=file -i <files>` (`.clang-format` at root).
- Lint: no `.clang-tidy`, no CI workflows. No sanitizer flags configured.

## Module & Directory Map
Single target `main` (src listed explicitly in CMakeLists.txt — **any new .cpp/.h must be added to `add_executable(main ...)`**).
- `src/main.cpp` — entry: `GameEngine game; game.run();`
- `src/engine/` — core engine
  - `GameEngine.{h,cpp}` — top-level loop: processEvents → tick(dt) → render; owns window + all subsystems; accessors `getRenderer()/getGameManager()/getResources()/getSettings()/getInputHandler()`.
  - `RenderEngine.{h,cpp}` — SFML camera/view; game view 475×230, `mapPixelToWorld()`; `GameEngine` is fwd-declared (friend-style coupling).
  - `InputHandler.{h,cpp}` — SFML event → game input.
  - `resource/` — asset pipeline: `DataManager` (JSON-driven asset registry, nlohmann json), `TextureAtlas` (sprite sheets), `SpriteSheet` (animated sprites), `ResourceManager` (owns atlas + data; default-constructs DataManager with self-ref).
  - `debug/` — ImGui debug overlay: `DebugManager` + `DebugInstance` base (virtual start/end/tick/renderMenu/renderComponents; impls `PlayerDebug`, `QuaterbackDebug`) + `DebugState`.
  - `font/BitmapFont.{h,cpp}` — pixel/bitmap font rendering (uses `resources/fonts/retro_font.fnt` + atlas png).
- `src/gameplay/` — game logic: `GameManager` (quarter/game-clock state, HUD text), `entities/` (`Entity` abstract base: virtual dtor, setPosition/getPosition/render/tick; `Player`, `Football`, `ThrowPath`).
- `src/hud/GameHUD.{h,cpp}` — in-game HUD rendering.
- `src/util/` — `Configuration.h` (plain structs: `Debug`, `Preferences`, `Configuration` — game tuning constants), `ImGuiHelper.h`.
- `resources/` — runtime assets (NOT compiled): `data/sprites/*.json` (sprite/texture metadata), `assets/*.png` (field, icon, spritesheets), `fonts/` (retro font fnt+atlas), `examples/` (reference screenshots — ignore for code purposes).
- `imgui.ini` — ImGui window-layout persistence at repo root; generated at runtime.

## Infrastructure & Runtime
- No servers, databases, networking, containers, or deployment. Pure local SFML desktop app.
- Runtime config = `src/util/Configuration.h` structs (compiled in; not a file).
- Asset paths are relative to working dir (`resources/...`) — run binary from repo root or wherever resources resolve.
- No secrets, env vars, or CI/CD in repo.

## C++ Guardrails
- **Ownership:** pass-by-reference collaborators (`GameEngine&`, `Configuration&`, `DebugManager&`) stored as members — no owning pointers, no smart pointers in game code. Entities likely owned by containers in gameplay layer; check before adding ownership.
- **Errors:** exceptions (`std::runtime_error` in DataManager for missing JSON); no `std::expected`/status codes. Match existing style.
- **Threading:** none. Single-threaded SFML loop (event → tick → render). Do not introduce threads.
- **Style:** 4-space indent, no tabs, K&R braces, 280-col limit, short if/loops inline. `#pragma once` (not include guards). Header files listed in CMake sources.
- **Do NOT read/modify:** `cmake-build-debug/`, any `build/`, `imgui.ini`, FetchContent `_deps/` output, `resources/examples/` reference images. Don't touch LICENSE.md formatting.
- **Naming quirk:** `QuaterbackDebug` is a typo baked into filenames/class — preserve it unless explicitly asked to fix.
- Watch for pre-existing typos/bugs when editing (e.g. duplicate `if` check in `DataManager.h loadJson`).