// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "vulkan_swapchain.h"

namespace owari
{
    vulkan::VulkanSwapchain::VulkanSwapchain(VulkanContext &context, NativeWindow &native_window)
        : context_(context), native_window_(native_window), width_(native_window.get_width()), height_(native_window.get_height())
    {
        AT_CORE_VERIFY(
            !native_window_.create_vulkan_surface(context_.instance_, &surface_),
            "[Vulkan] create vulkan surface failed"
        );

        VkSurfaceCapabilitiesKHR surface_capabilities_khr = {};
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(context_.physical_devices_[0], surface_, &surface_capabilities_khr);
        log<Log::OWA>::debug("vulkan surface information > imagecount(min:{}, max:{})", surface_capabilities_khr.minImageCount, surface_capabilities_khr.maxImageCount);

        VkSwapchainCreateInfoKHR swapchain_create_info_khr = {
            .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
            .surface = surface_,
            .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
            .clipped = VK_TRUE
        };
        swapchain_create_info_khr.minImageCount = surface_capabilities_khr.minImageCount + (surface_capabilities_khr.maxImageCount > surface_capabilities_khr.minImageCount);
        swapchain_create_info_khr.imageExtent =
            surface_capabilities_khr.currentExtent.width == -1 ?
            VkExtent2D{
                surface_capabilities_khr.maxImageExtent.width,
                surface_capabilities_khr.maxImageExtent.height
            } :
            surface_capabilities_khr.currentExtent;
        swapchain_extent_ = swapchain_create_info_khr.imageExtent;
        swapchain_create_info_khr.imageArrayLayers = 1;
        swapchain_create_info_khr.preTransform = surface_capabilities_khr.currentTransform;
        swapchain_create_info_khr.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        swapchain_create_info_khr.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        if (surface_capabilities_khr.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
            swapchain_create_info_khr.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        if (surface_capabilities_khr.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT)
            swapchain_create_info_khr.imageUsage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        swapchain_create_info_khr.imageFormat = VK_FORMAT_B8G8R8A8_UNORM;
        swapchain_create_info_khr.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        // swapchain_create_info_khr.presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
        swapchain_create_info_khr.presentMode = VK_PRESENT_MODE_MAILBOX_KHR;

        AT_CORE_VERIFY(
            !vkCreateSwapchainKHR(context_.device_, &swapchain_create_info_khr, nullptr, &swapchain_),
            "[Vulkan] create swapchain failed"
        )

        uint32_t swapchain_image_count_;
        AT_CORE_VERIFY(
            !vkGetSwapchainImagesKHR(context_.device_, swapchain_, &swapchain_image_count_, nullptr),
            "[Vulkan] get swapchain image count failed"
        )
        swapchain_images_.resize(swapchain_image_count_);
        AT_CORE_VERIFY(
           !vkGetSwapchainImagesKHR(context_.device_, swapchain_, &swapchain_image_count_, swapchain_images_.data()),
           "[Vulkan] get swapchain image failed"
       )

        swapchain_image_views_.resize(swapchain_image_count_);
        VkImageViewCreateInfo imageViewCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = swapchain_create_info_khr.imageFormat,
            //.components = {}, //四个成员皆为VK_COMPONENT_SWIZZLE_IDENTITY
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 }
        };
        for (size_t i = 0; i < swapchain_image_count_; i++) {
            imageViewCreateInfo.image = swapchain_images_[i];
            AT_CORE_VERIFY(
                !vkCreateImageView(context_.device_, &imageViewCreateInfo, nullptr, &swapchain_image_views_[i]),
                "[Vulkan] create image view failed"
            )
        }


        VkAttachmentDescription attachmentDescription = {
            .format = swapchain_create_info_khr.imageFormat,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR
        };

        VkAttachmentReference attachmentReference = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
        VkSubpassDescription subpassDescription = {
            .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
            .colorAttachmentCount = 1,
            .pColorAttachments = &attachmentReference
        };

        VkSubpassDependency subpassDependency = {
            .srcSubpass = VK_SUBPASS_EXTERNAL,
            .dstSubpass = 0,
            .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .srcAccessMask = 0,
            .dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
            .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT
        };

        VkRenderPassCreateInfo renderPassCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
            .attachmentCount = 1,
            .pAttachments = &attachmentDescription,
            .subpassCount = 1,
            .pSubpasses = &subpassDescription,
            .dependencyCount = 1,
            .pDependencies = &subpassDependency
        };

        if (!swapchain_render_pass)
            vkCreateRenderPass(context_.device_, &renderPassCreateInfo, nullptr, &swapchain_render_pass);


        swapchain_framebuffers_.resize(swapchain_image_count_);
        VkFramebufferCreateInfo framebufferCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
            .renderPass = swapchain_render_pass,
            .attachmentCount = 1,
            .width = swapchain_create_info_khr.imageExtent.width,
            .height = swapchain_create_info_khr.imageExtent.height,
            .layers = 1
        };
        for (size_t i = 0; i < swapchain_image_count_; i++) {
            VkImageView attachment = swapchain_image_views_[i];
            framebufferCreateInfo.pAttachments = &attachment;
            vkCreateFramebuffer(context_.device_, &framebufferCreateInfo, nullptr, &swapchain_framebuffers_[i]);
        }

    }

    void vulkan::VulkanSwapchain::init()
    {
    }

    uint32_t vulkan::VulkanSwapchain::acquire_next_image(const VkSemaphore start_image_semaphore)
    {
        uint32_t image_index = 0;
        vkAcquireNextImageKHR(context_.device_, swapchain_, UINT64_MAX, start_image_semaphore, VK_NULL_HANDLE, &image_index);
        return image_index;
    }

    void vulkan::VulkanSwapchain::present(uint32_t image_index, const VkSemaphore over_render_semaphore)
    {
        VkPresentInfoKHR presentInfo = {
            .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
            .swapchainCount = 1,
            .pSwapchains = &swapchain_,
            .pImageIndices = &image_index
        };
        if (over_render_semaphore)
            presentInfo.waitSemaphoreCount = 1,
            presentInfo.pWaitSemaphores = &over_render_semaphore;

        vkQueuePresentKHR(context_.queue_master_, &presentInfo);
    }
} // owari