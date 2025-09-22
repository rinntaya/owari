// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

#include "owari/platform/platform-context.h"
#include "glfw_window.h"

namespace owari
{

    class GlfwContext final : public IPlatformContext
    {
    public:
        void init() override;
        void init_graphics() override;
        NativeWindow* create_window(NativeWindow::Specification spec) override;

        float get_scale_factor() const override;

        ~GlfwContext() override;
        virtual const char * get_vulkan_surface_extension() const;

    private:
        float scale_factor_ = 1.f;
        std::vector<GlfwWindow*> windows_;

        inline static bool glfw_initialized_ = false;
    };

}
