# ---------------- GLFW (build from source) ----------------
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# Linux: build the X11 backend only. Wayland needs extra dev tools (wayland-scanner, protocols),
# and X11 also runs on Wayland desktops through XWayland. Pass -DGLFW_BUILD_WAYLAND=ON to build it anyway.
if(NOT DEFINED GLFW_BUILD_WAYLAND)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "Build GLFW's Wayland backend")
endif()

add_subdirectory(GLFW)
add_library(ThirdParty::glfw ALIAS glfw)

# Prevent GLFW from including OpenGL headers (we use GLAD)
target_compile_definitions(glfw INTERFACE GLFW_INCLUDE_NONE)

# ---------------- GLM (header-only) ----------------
add_library(ThirdParty_glm INTERFACE)
add_library(ThirdParty::glm ALIAS ThirdParty_glm)

target_include_directories(ThirdParty_glm INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/glm
)

# ---------------- miniaudio (compile miniaudio.c) ----------------
add_library(ThirdParty_miniaudio STATIC
        ${CMAKE_CURRENT_SOURCE_DIR}/miniaudio/miniaudio.c
)
add_library(ThirdParty::miniaudio ALIAS ThirdParty_miniaudio)

target_include_directories(ThirdParty_miniaudio SYSTEM PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/miniaudio
)

target_compile_definitions(ThirdParty_miniaudio PUBLIC
        MA_NO_ENCODING      # we only play files, never write them
        MA_NO_GENERATION    # no built-in waveform/noise generators
)

if(UNIX AND NOT APPLE)
    find_package(Threads REQUIRED)
    target_link_libraries(ThirdParty_miniaudio PUBLIC Threads::Threads m ${CMAKE_DL_LIBS})
endif()

# ---------------- STB (header-only) ----------------
add_library(ThirdParty_stb INTERFACE)
add_library(ThirdParty::stb ALIAS ThirdParty_stb)

target_include_directories(ThirdParty_stb INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/stb
)

# ---------------- GLAD (compile glad.c) ----------------
add_library(ThirdParty_glad STATIC
  ${CMAKE_CURRENT_SOURCE_DIR}/glad/src/glad.c
)
add_library(ThirdParty::glad ALIAS ThirdParty_glad)

target_include_directories(ThirdParty_glad PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/glad/include
)

# ---------------- nlohmann JSON (header-only) ----------------
add_library(ThirdParty_nlohmann INTERFACE)
add_library(ThirdParty::nlohmann ALIAS ThirdParty_nlohmann)

target_include_directories(ThirdParty_nlohmann INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/nlohmann
)

# ---------------- VGLTF (header-only) ----------------
add_library(ThirdParty_cgltf INTERFACE)
add_library(ThirdParty::cgltf ALIAS ThirdParty_cgltf)

target_include_directories(ThirdParty_cgltf SYSTEM INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/cgltf
)

set_target_properties(ThirdParty_glad PROPERTIES POSITION_INDEPENDENT_CODE ON)
set_target_properties(ThirdParty_glad ThirdParty_miniaudio PROPERTIES POSITION_INDEPENDENT_CODE ON)