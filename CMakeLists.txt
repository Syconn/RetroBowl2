cmake_minimum_required(VERSION 3.28)
project(RetroBowl2 LANGUAGES CXX)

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

# Tell ImGui-SFML where Dear ImGui's source files are
set(IMGUI_DIR "${imgui_SOURCE_DIR}")

# Use the SFML targets already provided by FetchContent
set(IMGUI_SFML_FIND_SFML OFF)

# Disable optional demo executable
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