// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "vulkan_context.h"

#include "vulkan_swapchain.h"

namespace owari::vulkan
{

    static PFN_vkDebugUtilsMessengerCallbackEXT debug_utils_messenger_callback = [](
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageTypes,
        const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
        void *pUserData
    )-> VkBool32 {

        log<Log::OWA>::error("[Vulkan {}] {}\n", pCallbackData->pMessageIdName, pCallbackData->pMessage);
        return VK_FALSE;
    };

    std::string queue_flags_ToString(const VkQueueFlags flags) {
        std::string result;
        if (flags & VK_QUEUE_GRAPHICS_BIT)  result += "GRAPHICS | ";
        if (flags & VK_QUEUE_COMPUTE_BIT)   result += "COMPUTE | ";
        if (flags & VK_QUEUE_TRANSFER_BIT)  result += "TRANSFER | ";
        if (flags & VK_QUEUE_SPARSE_BINDING_BIT) result += "SPARSE_BINDING | ";
        if (flags & VK_QUEUE_PROTECTED_BIT) result += "PROTECTED | ";

        if (!result.empty()) {
            result.resize(result.size() - 3); // 移除最后一个 " | "
        }
        return result;
    }

    VkResult VulkanContext::get_lastest_api_version()
    {
        if (vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"))
            return vkEnumerateInstanceVersion(&version_);
        return VK_SUCCESS;
    }

    void VulkanContext::init()
    {
        AT_CORE_VERIFY(!get_lastest_api_version(), "[Vulkan] get vulkan version failed")

        VkApplicationInfo app_info = {
            .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
            .pApplicationName = app_ref_->moniker().c_str(),
            .pEngineName = "OwariAishite Engine",
            .engineVersion = VK_MAKE_VERSION(0, 0, 1),
            .apiVersion = version_
        };

        const char *instance_layers[] = {"VK_LAYER_KHRONOS_validation"};
        const char *instance_extensions[] = {
            VK_EXT_DEBUG_UTILS_EXTENSION_NAME,
            VK_KHR_SURFACE_EXTENSION_NAME,
            PlatformContext::get_vulkan_surface_extension()
        };

        const VkInstanceCreateInfo instance_create_info = {
            .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
            .pApplicationInfo = &app_info,
            .enabledLayerCount = std::size(instance_layers),
            .ppEnabledLayerNames = instance_layers,
            .enabledExtensionCount = std::size(instance_extensions),
            .ppEnabledExtensionNames = instance_extensions
        };
        AT_CORE_VERIFY(
            !vkCreateInstance(&instance_create_info, nullptr, &instance_),
            "[Vulkan] vulkan create instance failed"
        );

        log<Log::OWA>::debug("[Vulkan] vulkan instance created, current version: {}.{}.{}",
                             VK_VERSION_MAJOR(version_),
                             VK_VERSION_MINOR(version_),
                             VK_VERSION_PATCH(version_)
        );


        vkCreateDebugUtilsMessengerEXT =
            reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(vkGetInstanceProcAddr(instance_, "vkCreateDebugUtilsMessengerEXT"));
        AT_CORE_ASSERT(vkCreateDebugUtilsMessengerEXT, "[Vulkan] get debug function \"vkCreateDebugUtilsMessengerEXT\" failed")

        const VkDebugUtilsMessengerCreateInfoEXT debug_messenger_create_info = {
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
            .messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
            .messageType =
            VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
            .pfnUserCallback = debug_utils_messenger_callback
        };
        AT_CORE_VERIFY(
            !vkCreateDebugUtilsMessengerEXT(instance_, &debug_messenger_create_info, nullptr, &debug_utils_messenger_),
            "[Vulkan] vulkan create debug messenger failed"
        );


        uint32_t device_count;
        AT_CORE_VERIFY(
            !vkEnumeratePhysicalDevices(instance_, &device_count, nullptr),
            "[Vulkan] failed to get the count of physical devices"
        )
        AT_CORE_ASSERT(device_count, "[Vulkan] failed to find any physical device support vulkan")

        physical_devices_.resize(device_count);
        AT_CORE_VERIFY(
          !vkEnumeratePhysicalDevices(instance_, &device_count, physical_devices_.data()),
          "[Vulkan] failed to enumerate physical devices"
        )
        physical_device_ = physical_devices_[0];

        log<Log::OWA>::info("Get Physical Devices List >");
        for (int i = 0; i < device_count; i++) {
            VkPhysicalDeviceProperties props;
            vkGetPhysicalDeviceProperties(physical_devices_[i], &props);
            std::cout <<  std::format("                                   {}: {}", i, props.deviceName) << " > \n";

            uint32_t queue_family_count = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(physical_devices_[i], &queue_family_count, nullptr);

            std::vector<VkQueueFamilyProperties> queue_family_properties(queue_family_count);
            vkGetPhysicalDeviceQueueFamilyProperties(physical_devices_[i], &queue_family_count, queue_family_properties.data());

            for (uint32_t i1 = 0; i1 < queue_family_count; i1++) {
                const auto& vk_queue_family_properties = queue_family_properties[i1];
                std::string flag_str = queue_flags_ToString(vk_queue_family_properties.queueFlags);
                std::cout << std::format(
                    "                                                            Queue Family {}: flags> {}, count> {}\n",
                    i1,
                    flag_str,
                    vk_queue_family_properties.queueCount
                );
            }
        }
        std::cout << "\n";

        float queuePriority = 1.f;
        VkDeviceQueueCreateInfo queue_create_infos[] = {
            {
                .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                .queueFamilyIndex = 0,
                .queueCount = 1,
                .pQueuePriorities = &queuePriority
            }
        };
        VkPhysicalDeviceFeatures physicalDeviceFeatures;
        vkGetPhysicalDeviceFeatures(physical_devices_[0], &physicalDeviceFeatures);
        const char *device_extensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
        VkDeviceCreateInfo deviceCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
            .queueCreateInfoCount = std::size(queue_create_infos),
            .pQueueCreateInfos = queue_create_infos,
            .enabledExtensionCount = std::size(device_extensions),
            .ppEnabledExtensionNames = device_extensions,
            .pEnabledFeatures = &physicalDeviceFeatures
        };
        AT_CORE_VERIFY(
            !vkCreateDevice(physical_devices_[0], &deviceCreateInfo, nullptr, &device_),
            "[Vulkan] create vulkan logic device failed"
        );
        vkGetDeviceQueue(device_, 0, 0, &queue_master_);
        AT_CORE_VERIFY(queue_master_, "[Vulkan] get vulkan logic device target queue failed");


    }

    Swapchain* VulkanContext::create_swapchain(NativeWindow &native_window)
    {
        return new VulkanSwapchain(*this, native_window);
    }

    VulkanContext::~VulkanContext() = default;
}
