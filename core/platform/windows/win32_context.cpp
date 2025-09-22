// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)


#include "win32_context.h"


namespace owari
{
    void Win32Context::init()
    {
        if (!glfw_initialized_)
        {
            glfwSetErrorCallback([](int error_code, const char* description) {
               log<Log::OWA>::error("GLFW error({}): {}", error_code, description);
            });
            AT_CORE_VERIFY(glfwInit(), "Failed to initialize GLFW");
            glfw_initialized_ = true;
        }

        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        glfwGetMonitorContentScale(monitor, &scale_factor_, nullptr);
    }

    void Win32Context::init_graphics()
    {
    }

    NativeWindow* Win32Context::create_window(NativeWindow::Specification spec)
    {
        spec.height *= scale_factor_;
        spec.width *= scale_factor_;

        const auto window = new GLFWWindow(spec);
        windows_.push_back(window);
        return window;
    }

    float Win32Context::get_scale_factor() const
    {
        return scale_factor_;
    }

    Win32Context::~Win32Context()
    {
        if (!glfw_initialized_) return;
        for (const auto window : windows_)
            delete window;

        glfwTerminate();
        glfw_initialized_ = false;
    }



    IPlatformContext* IPlatformContext::Create()
    {
        return new Win32Context();
    }
}
