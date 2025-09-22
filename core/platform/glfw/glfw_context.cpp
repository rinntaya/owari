// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)


#include "glfw_context.h"


namespace owari
{
    void GlfwContext::init()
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

    void GlfwContext::init_graphics()
    {
    }

    NativeWindow* GlfwContext::create_window(NativeWindow::Specification spec)
    {
        spec.height *= scale_factor_;
        spec.width *= scale_factor_;

        const auto window = new GLFWWindow(spec);
        windows_.push_back(window);
        return window;
    }

    float GlfwContext::get_scale_factor() const
    {
        return scale_factor_;
    }

    GlfwContext::~GlfwContext()
    {
        if (!glfw_initialized_) return;
        for (const auto window : windows_)
            delete window;

        glfwTerminate();
        glfw_initialized_ = false;
    }


    IPlatformContext* IPlatformContext::Create()
    {
        return new GlfwContext();
    }
}
