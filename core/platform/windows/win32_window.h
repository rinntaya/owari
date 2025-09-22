// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

#include "owari/platform/window.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>


namespace owari
{
   class GLFWWindow final : public NativeWindow
   {
   public:
       explicit GLFWWindow(const Specification &spec);
       ~GLFWWindow() override;

       void on_update() override;
       uint32_t get_width() const override {return data_.width;}
       uint32_t get_height() const override {return data_.height;}

       bool get_resizable() const override;
       bool get_fullscreen() const override;

       void* native_handle() const override {return glfw_window_;}
       void set_event_callback(const EventCallbackFn &callback) override { data_.event_callback = callback; }


       int32_t create_vulkan_surface(VkInstance &vk_instance, VkSurfaceKHR *vk_surface_khr) override;

#if _AT_DEBUG
   private:
       void _debug_title_fps_() const
       {
           static double time0 = glfwGetTime();
           static double time1;
           static double dt;
           static int dframe = -1;
           static std::stringstream info;
           time1 = glfwGetTime();
           dframe++;
           if ((dt = time1 - time0) >= 1) {
               info.precision(1);
               info << data_.title << "              ◈ DEBUG≫  " << std::fixed << dframe / dt << " FPS";
               glfwSetWindowTitle(glfw_window_, info.str().c_str());
               info.str("");
               time0 = time1;
               dframe = 0;
           }
       }


   private:
#endif

   private:

       GLFWwindow *glfw_window_;
       struct WindowData
       {
           std::string title;
           uint32_t width, height;

           EventCallbackFn event_callback;
       };
       WindowData data_;
   };
} // owari