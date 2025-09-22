// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

#include "owari/platform/platform-context.h"
#include "win32_window.h"

namespace owari
{

    class Win32Context final : public IPlatformContext
    {
    public:
        void init() override;
        void init_graphics() override;
        NativeWindow* create_window(NativeWindow::Specification spec) override;

        float get_scale_factor() const override;

        ~Win32Context() override;
        const char * get_vulkan_surface_extension() const override
        {
            return "VK_KHR_win32_surface";
        }

    private:
        float scale_factor_ = 1.f;
        std::vector<GLFWWindow*> windows_;

        inline static bool glfw_initialized_ = false;
    };

}
