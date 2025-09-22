// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include "owari/events/event.h"

struct VkInstance_T;
struct VkSurfaceKHR_T;
using VkInstance = VkInstance_T*;
using VkSurfaceKHR = VkSurfaceKHR_T*;


namespace owari
{
    using EventCallbackFn = std::function<void(Event&)>;

    // Interface representing a desktop system based Window
    class NativeWindow
    {
        EventCallbackFn callback_;
    public:
        struct Specification
        {
            std::string title;
            uint32_t width, height;
            bool hidden = false;

            explicit Specification(std::string title = "Owari Content",
                                 const uint32_t width = 1280,
                                 const uint32_t height = 720,
                                 const bool hidden = false)
            : title(std::move(title)), width(width), height(height), hidden(hidden)
            {
            }
        };
    public:
        virtual ~NativeWindow() = default;

        virtual void on_update() = 0;

        // Window attributes
        virtual uint32_t get_width() const = 0;
        virtual uint32_t get_height() const = 0;
        virtual bool get_resizable() const = 0;
        virtual bool get_fullscreen() const = 0;

        virtual void set_event_callback(const EventCallbackFn& callback) { callback_ = callback; }
        virtual void* native_handle() const = 0;

        /**
         * @brief Vulkan graphics context specific functions
         *
         * @param vk_instance Vulkan instance handle
         * @param vk_surface_khr Target Vulkan surface handle
         * @return The result of create surface
        */
        virtual int32_t create_vulkan_surface(VkInstance &vk_instance,VkSurfaceKHR *vk_surface_khr) = 0;
    };

    // struct WindowHandle
    // {
    //     uint32_t handle;
    //
    //     Window& operator*()
    //     {
    //         return *Win32PlatformManager::get_window(handle);
    //     }
    //
    // };
}
