cmake_minimum_required(VERSION 3.14)
project(OpenX_Engine)

include(FetchContent)

FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.3)
FetchContent_MakeAvailable(glm)

include_directories(include)
set(SOURCES
    src/game/Main.cxx
    src/engine/glad.c
    src/engine/GLRenderer.cxx
)

if(WIN32)
    list(APPEND SOURCES src/engine/DX11Renderer.cxx)
    set(PLATFORM_LIBS d3d11 dxgi d3dcompiler)
endif()

find_package(OpenGL REQUIRED)
list(APPEND PLATFORM_LIBS ${OPENGL_LIBRARIES})

if(UNIX)
    list(APPEND PLATFORM_LIBS dl)
endif()

add_executable(OpenX_Engine ${SOURCES})
target_link_libraries(OpenX_Engine glfw glm::glm ${PLATFORM_LIBS})