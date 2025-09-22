// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include <functional>

#include "window.h"
#include "owari/events/event.h"


namespace owari
{
    using EventCallbackFn = std::function<void(Event&)>;



    struct Monitor {

        struct Size {
            int width;
            int height;
        };

        struct Point {
            int x;
            int y;
        };
        struct Rect {
            int x;
            int y;
            int width;
            int height;
        };

        std::string name;
        Rect bounds;
        Rect work_area;
        float dpi_x;
        float dpi_y;
        bool is_primary;
    };

    /**
     * @brief Platform related context
     *
     * @todo To use native platform API (such as "Windows.h") instead of glfw
     */
    class IPlatformContext {
        EventCallbackFn callback_;
    public:
        virtual void init() = 0;
        // maybe opengl need?
        virtual void init_graphics() = 0;
        virtual ~IPlatformContext() = default;

        /**
         * @param spec Create information with native window (should be scalable)
         * @return A native window object ptr
         *
         * @todo Make the method scalable, such as windows11 dark mode (maybe?)
                 或者类似无扩展，只是当前平台无法做到就忽略此参数？ (it's not important （*＾-＾*）)
         */
        virtual NativeWindow* create_window(NativeWindow::Specification spec) = 0;


        // method with monitor information getter
        // TODO: virtual float get_dpi_x() const = 0;
        // TODO: virtual float get_dpi_y() const = 0;
        virtual float get_scale_factor() const = 0;
        // TODO: virtual std::vector<Monitor> get_monitors() const = 0;
        // TODO: virtual Monitor get_primary_monitor() const = 0;


        // method with os information getter
        // TODO: virtual std::string get_platform_name() const = 0;
        // TODO: virtual std::string get_version() const = 0;


        virtual void set_event_callback(const EventCallbackFn& callback) { callback_ = callback; }
        static IPlatformContext* Create();
        virtual const char* get_vulkan_surface_extension() const = 0;
    };

    class PlatformContext
    {
        inline static IPlatformContext *context_ = nullptr;
    public:
        static void init()
        {
            context_ = IPlatformContext::Create();
            context_->init();
        }
        static float get_scale_factor()
        {
            return context_->get_scale_factor();
        }

        static NativeWindow* create_window(const NativeWindow::Specification &spec)
        {
            return context_->create_window(spec);
        }


        static void shutdown()
        {
            delete context_;
        }
        static const char* get_vulkan_surface_extension()
        {
            return context_->get_vulkan_surface_extension();
        }
    };


}
