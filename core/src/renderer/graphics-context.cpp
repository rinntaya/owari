// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "owari/renderer/graphics-context.h"
#include "graphics/vulkan/vulkan_context.h"

namespace owari
{
    IGraphicsContext::IGraphicsContext(Application *app_ref)
        : app_ref_(app_ref)
    {
    }


    IGraphicsContext* IGraphicsContext::Create(Application *app_ref, const GraphicsAPI &api)
    {
        switch (api)
        {
            case GraphicsAPI::Vulkan:
                return new vulkan::VulkanContext(app_ref);
            default: break;
        }

        AT_CORE_ASSERT(false, "invalid graphics context");
        return nullptr;
    }
}
