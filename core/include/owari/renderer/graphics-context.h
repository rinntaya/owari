// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include "swapchain.h"

namespace owari
{
    class Application;

    enum class GraphicsAPI
    {
        Vulkan,
        // TODO: only support vulkan now!
        OpenGL,
        Direct3D,
        Metal
    };

    class IGraphicsContext
    {
    protected:
        Application *app_ref_;
    public:
        virtual GraphicsAPI graphics_api() const = 0;
        virtual uint32_t version() = 0;

        explicit IGraphicsContext(Application *app_ref);
        virtual ~IGraphicsContext() = default;
        virtual void init() = 0;
        static IGraphicsContext* Create(Application *app_ref, const GraphicsAPI &api);

    public:
        virtual Swapchain* create_swapchain(NativeWindow &native_window) = 0;
    };
}
