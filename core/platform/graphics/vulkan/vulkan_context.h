// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

#include <vulkan/vulkan.h>
#include "owari/renderer/graphics-context.h"

namespace owari::vulkan
{
    class VulkanDevice
    {
    public:
        VulkanDevice() = default;
        ~VulkanDevice() { destroy(); }
        bool support_surface(VkSurfaceKHR &verify_surface);
        void init();
        void destroy();
    private:
        VkDevice device_ = VK_NULL_HANDLE;
    };


    class VulkanContext final : public IGraphicsContext
    {
    public:
        GraphicsAPI graphics_api() const override{return GraphicsAPI::Vulkan;}

        explicit VulkanContext(Application *app_ref)
            : IGraphicsContext(app_ref)
        {
        }

        ~VulkanContext() override;
        VkResult get_lastest_api_version();
        void init() override;
        uint32_t version() override { return version_; }

    public:
        Swapchain* create_swapchain(NativeWindow &native_window) override;




    private:
        // use for inner
        PFN_vkCreateDebugUtilsMessengerEXT vkCreateDebugUtilsMessengerEXT{nullptr};
        VkDebugUtilsMessengerEXT debug_utils_messenger_{VK_NULL_HANDLE};

    private:
        //// TEMP //////////////////////////////////
        friend class Application;
        friend class ImguiLayer;
        ////////////////////////////////////////////


        friend class VulkanSwapchain;
        VkInstance instance_ = VK_NULL_HANDLE;
        uint32_t version_{0};
        VkDevice device_ = VK_NULL_HANDLE;
        VkPhysicalDevice physical_device_ = VK_NULL_HANDLE;
        VkQueue queue_master_ =VK_NULL_HANDLE;

        std::vector<VkPhysicalDevice> physical_devices_{};
    };
} // owari
