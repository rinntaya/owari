// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)


#include "win32_window.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "imm32.lib")
#include <dwmapi.h>

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>


#include "stb/stb_image.h"


namespace owari
{
    GLFWWindow::GLFWWindow(const Specification &spec) :
        glfw_window_(nullptr)
    {
        data_.title = spec.title;
        data_.width = spec.width;
        data_.height = spec.height;

        log<Log::OWA>::info("Create WIN32 window (with glfw) \"{}\" (physical pixel: {}, {})", data_.title,
                            data_.width,
                            data_.height);

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_VISIBLE, spec.hidden? GLFW_FALSE : GLFW_TRUE);
        glfw_window_ = glfwCreateWindow(
            static_cast<int>(spec.width),
            static_cast<int>(spec.height),
            data_.title.c_str(), nullptr, nullptr);

#include "asserts/icon/owari_light.h"

        int width, height, channels;
        if (unsigned char* pixels = stbi_load_from_memory(__light_owari_png, __light_owari_png_len, &width,
                                                          &height,
                                                          &channels, 4)) {
            GLFWimage image;
            image.width = width;
            image.height = height;
            image.pixels = pixels;
            glfwSetWindowIcon(glfw_window_, 1, &image);
            stbi_image_free(pixels);
        }


        const HWND hwnd = glfwGetWin32Window(glfw_window_);
        constexpr BOOL use_dark_mode = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &use_dark_mode, sizeof(use_dark_mode));
        ImmAssociateContext(hwnd, nullptr); // stop IME
        glfwSetWindowUserPointer(glfw_window_, &data_);


        
 // Set GLFW callbacks
        glfwSetWindowSizeCallback(glfw_window_, [](GLFWwindow* window, const int width, const int height) {
            const auto data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            data->width = width;
            data->height = height;

            WindowResizeEvent event(width, height);
            data->event_callback(event);
        });
        glfwSetWindowCloseCallback(glfw_window_, [](GLFWwindow* window) {
            const WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            WindowCloseEvent event;
            data->event_callback(event);
        });
        glfwSetKeyCallback(glfw_window_, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
            const auto data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            const auto keycode = static_cast<KeyCode>(key);

            switch (action) {
                case GLFW_PRESS: {
                    KeyPressedEvent event(keycode, scancode);
                    data->event_callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    KeyReleasedEvent event(keycode, scancode);
                    data->event_callback(event);
                    break;
                }
                case GLFW_REPEAT: {
                    KeyPressedEvent event(keycode, scancode, true);
                    data->event_callback(event);
                    break;
                }
                default: break;
            }
        });
        glfwSetCharCallback(glfw_window_, [](GLFWwindow* window, const unsigned int keycode) {
            const auto data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            KeyTypedEvent event(keycode);
            data->event_callback(event);
        });

        glfwSetMouseButtonCallback(glfw_window_, [](GLFWwindow* window, int button, int action, int mods) {
            const auto data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            const auto keycode = static_cast<MouseCode>(button);

            switch (action) {
                case GLFW_PRESS: {
                    MouseButtonPressedEvent event(keycode);
                    data->event_callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    MouseButtonReleasedEvent event(keycode);
                    data->event_callback(event);
                    break;
                }

                default: break;
            }
        });
        glfwSetScrollCallback(glfw_window_, [](GLFWwindow* window, double xoffset, double yoffset) {
            const auto data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            MouseScrolledEvent event(xoffset, yoffset);
            data->event_callback(event);
        });
        glfwSetCursorPosCallback(glfw_window_, [](GLFWwindow* window, double xpos, double ypos) {
            const auto data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        
            MouseMovedEvent event(xpos, ypos);
            data->event_callback(event);
        });
    }

    GLFWWindow::~GLFWWindow()
    {
        glfwDestroyWindow(glfw_window_);
    }

    void GLFWWindow::on_update()
    {
#ifdef _AT_DEBUG
        _debug_title_fps_();
#endif
        // while (glfwGetWindowAttrib(glfw_window_, GLFW_ICONIFIED))
        //     glfwWaitEvents();
        glfwPollEvents();
    }



    bool GLFWWindow::get_resizable() const
    {
        return true;
    }

    bool GLFWWindow::get_fullscreen() const
    {
        return false;
    }

    int32_t GLFWWindow::create_vulkan_surface(VkInstance &vk_instance,VkSurfaceKHR *vk_surface_khr)
    {
        return glfwCreateWindowSurface(vk_instance, glfw_window_, nullptr, vk_surface_khr);
    }
} // owari