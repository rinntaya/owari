// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include "vulkan_context.h"
#include "owari/renderer/swapchain.h"

namespace owari::vulkan
{
    class VulkanSwapchain final : public Swapchain
    {
        VulkanContext& context_;
    public:
        VulkanSwapchain(VulkanContext &context, NativeWindow &native_window);


        void init() override;

        uint32_t acquire_next_image(VkSemaphore start_image_semaphore);
        void present(uint32_t image_index, VkSemaphore over_render_semaphore);

        uint32_t get_width() const override{return width_;}
        uint32_t get_height() const override{return height_;}

        inline static VkRenderPass swapchain_render_pass = VK_NULL_HANDLE;
    private:
        //// TEMP //////////////////////////////////
        friend class Application;
        ////////////////////////////////////////////

        VkSwapchainKHR swapchain_ = VK_NULL_HANDLE;
        std::vector<VkImage> swapchain_images_;
        VkExtent2D swapchain_extent_;
        std::vector<VkImageView> swapchain_image_views_;
        std::vector<VkFramebuffer> swapchain_framebuffers_;


        VkSurfaceKHR surface_;
        NativeWindow& native_window_;
        uint32_t width_, height_;
    };
} // owari