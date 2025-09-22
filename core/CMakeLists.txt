cmake_minimum_required(VERSION 4.0)
project(core)

set(CMAKE_CXX_STANDARD 23)


# ---source files------------------------------------------------------------
set(HEADERS
        include/owari.h
        include/owari/entrypoint.h
        include/owari/core.h
        include/owari/core/logger.h
        include/owari/core/application.h
        include/owari/core/layer.h
        include/owari/core/platform.h
        include/owari/core/assert.h
        include/owari/core/threadpool.h

        include/owari/events/event.h
        include/owari/events/mouse.h
        include/owari/events/keyboard.h
        include/owari/events/application.h
        include/owari/math/core.h

        include/owari/platform/platform-context.h
        include/owari/platform/window.h
        include/owari/renderer/graphics-context.h
        include/owari/renderer/swapchain.h
)
set(SOURCES
        vendor/stb/stb_image.cpp

        src/core/application.cpp
        src/core/logger.cpp
        src/renderer/graphics-context.cpp
        platform/graphics/vulkan/vulkan_swapchain.cpp
        platform/graphics/vulkan/vulkan_swapchain.h
        include/owari/core/timestep.h
        src/core/layer.cpp
        include/owari/utils/imgui-layer.h
        src/utils/imgui-layer.cpp
        include/owari/renderer/render-queue.h
        include/owari/renderer/render-pack.h
        src/renderer/render-pack.cpp
        src/renderer/render-queue.cpp
)
file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)
file(GLOB_RECURSE GRAPHICS_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/graphics/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/graphics/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/graphics/*.h"
)

file(GLOB_RECURSE WIN32_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows/*.h"
)
set(WINDOWS_FILES
        vendor/imgui/backends/imgui_impl_glfw.cpp

#        platform/glfw/glfw_context.h
#        platform/glfw/glfw_context.cpp
#        platform/glfw/glfw_window.h
#        platform/glfw/glfw_window.cpp
)
set(UNIX_FILES
)

add_library(core STATIC ${SOURCES} ${SRC_FILES} ${GRAPHICS_FILES} ${HEADERS})
add_library(Owari::Engine ALIAS core)
target_sources(core
        PRIVATE
        $<$<PLATFORM_ID:Windows>:${WINDOWS_FILES} ${WIN32_FILES}>
        $<$<PLATFORM_ID:Linux>:${UNIX_FILES}>
)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src FILES ${SRC_FILES})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/platform/graphics FILES ${GRAPHICS_FILES})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/platform/windows FILES ${WIN32_FILES})
# ---------------------------------------------------------------------------


# ---project config----------------------------------------------------------

target_precompile_headers (core PRIVATE src/atpch.h)
target_include_directories(core
        PRIVATE src
        PRIVATE platform
        PRIVATE vendor
        PRIVATE .
)
target_compile_definitions(core PRIVATE _AT_ENGINE)
target_compile_definitions(core
        PUBLIC
        $<$<CONFIG:Debug>:_AT_DEBUG>
)
target_include_directories(core PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)


set_target_properties(core PROPERTIES OUTPUT_NAME "owariengine")
# ---------------------------------------------------------------------------



# ---dependencies of core----------------------------------------------------
set(VULKAN_SDK $ENV{VULKAN_SDK})
set(ShaderLibs_Debug
        "${VULKAN_SDK}/Lib/shaderc_sharedd.lib"
        "${VULKAN_SDK}/Lib/spirv-cross-cored.lib"
        "${VULKAN_SDK}/Lib/spirv-cross-glsld.lib"
        "${VULKAN_SDK}/Lib/SPIRV-Toolsd.lib"
)
set(ShaderLibs_Release
        "${VULKAN_SDK}/Lib/shaderc_shared.lib"
        "${VULKAN_SDK}/Lib/spirv-cross-core.lib"
        "${VULKAN_SDK}/Lib/spirv-cross-glsl.lib"
)
# ---------------------------------------------------------------------------
find_package(Vulkan REQUIRED)
add_subdirectory(vendor/spdlog)
add_subdirectory(vendor/glm)
add_subdirectory(vendor/glfw)
# --↑ subdir manager

# --↓ link to target
target_link_libraries(core PRIVATE Vulkan::Vulkan)
target_link_libraries(core PRIVATE
        $<$<CONFIG:Debug>:${ShaderLibs_Debug}>
        $<$<CONFIG:Release>:${ShaderLibs_Release}>
)
target_link_libraries(core PUBLIC spdlog)
target_link_libraries(core PUBLIC glm)
target_link_libraries(core PRIVATE glfw)
# ---------------------------------------------------------------------------
target_sources(core PRIVATE
    vendor/imgui/imgui.cpp
    vendor/imgui/imgui_draw.cpp
    vendor/imgui/imgui_tables.cpp
    vendor/imgui/imgui_widgets.cpp
    vendor/imgui/imgui_demo.cpp
    vendor/imgui/backends/imgui_impl_opengl3.cpp
#    vendor/imgui/backends/imgui_impl_vulkan.cpp
    platform/imgui_impl_vulkan.cpp # new imgui official vulkan backends has some semaphores problem, use old version
)
target_include_directories(core
    PUBLIC vendor/imgui
    PRIVATE vendor/imgui/backends
)
# ---------------------------------------------------------------------------