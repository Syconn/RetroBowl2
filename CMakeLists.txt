cmake_minimum_required(VERSION 3.28)
project(RetroBowl2 LANGUAGES CXX)

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)

# ---------------- SFML ----------------

FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
FetchContent_MakeAvailable(SFML)

# ---------------- nlohmann/json ----------------
FetchContent_Declare(json
        URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json)

# ---------------- Dear ImGui ----------------
FetchContent_Declare(imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG v1.91.9b
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(imgui)

set(IMGUI_DIR "${imgui_SOURCE_DIR}")
set(IMGUI_SFML_FIND_SFML OFF)
set(IMGUI_SFML_BUILD_EXAMPLES OFF)

FetchContent_Declare(imgui-sfml
        GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
        GIT_TAG master
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(imgui-sfml)

# ---------------- Game ----------------
add_executable(main
        src/main.cpp
        src/engine/GameEngine.cpp
        src/engine/GameEngine.h
        src/gameplay/entities/Player.cpp
        src/gameplay/entities/Player.h
        src/engine/RenderEngine.cpp
        src/engine/RenderEngine.h
        src/engine/debug/DebugManager.cpp
        src/engine/debug/DebugManager.h
        src/util/Configuration.h
        src/engine/debug/PlayerDebug.cpp
        src/engine/debug/PlayerDebug.h
        src/gameplay/GameManager.cpp
        src/gameplay/GameManager.h
        src/util/ImGuiHelper.h
        src/engine/debug/DebugInstance.h
        src/engine/debug/DebugState.h
        src/engine/font/BitmapFont.cpp
        src/engine/font/BitmapFont.h
        src/hud/GameHUD.cpp
        src/hud/GameHUD.h
        src/engine/InputHandler.cpp
        src/engine/InputHandler.h
        src/engine/debug/QuaterbackDebug.cpp
        src/engine/debug/QuaterbackDebug.h
        src/gameplay/entities/Football.cpp
        src/gameplay/entities/Football.h
        src/gameplay/entities/Entity.h
        src/gameplay/entities/ThrowPath.cpp
        src/gameplay/entities/ThrowPath.h
        src/engine/resource/DataManager.cpp
        src/engine/resource/DataManager.h
        src/engine/resource/ResourceManager.cpp
        src/engine/resource/ResourceManager.h
        src/engine/resource/TextureAtlas.cpp
        src/engine/resource/TextureAtlas.h
        src/engine/resource/textures/SpriteSheet.cpp
        src/engine/resource/textures/SpriteSheet.h
        src/engine/resource/SaveSystem.cpp
        src/engine/resource/SaveSystem.h
        src/engine/resource/ShaderManager.cpp
        src/engine/resource/ShaderManager.h
        src/gameplay/entities/FootballTrail.h
        src/gameplay/entities/FootballTrail.cpp
        src/gameplay/entities/FootballTrail.h
        src/util/PlayerBody.h
        src/util/PlayerUniform.h
        src/util/Background.h
)

target_compile_features(main PRIVATE cxx_std_17)

target_link_libraries(main PRIVATE
        SFML::Graphics
        nlohmann_json::nlohmann_json
        ImGui-SFML::ImGui-SFML
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        PROPERTY VS_STARTUP_PROJECT main
)