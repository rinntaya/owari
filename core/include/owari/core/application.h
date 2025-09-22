// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

#include <string>

#include "layer.h"
#include "threadpool.h"
#include "owari/events/application.h"
#include "owari/platform/window.h"
#include "owari/renderer/graphics-context.h"
#include "owari/platform/platform-context.h"
#include "owari/utils/imgui-layer.h"


namespace owari
{
    namespace vulkan
    {
        class VulkanSwapchain;
    }

    class OWARI_API Application
    {

    public:
        struct CommandLineArgs
        {
            int count = 0;
            char **args = nullptr;

            const char* operator[](const int index) const
            {
                return args[index];
            }
        };
        struct Specification
        {
            std::string moniker = "Owariaishite / 妄想と奇跡が共存していた";
            std::string working_directory{};
            CommandLineArgs command_line_args;
        };


    public:
        static Application* instance() { return instance_; }
        std::string& moniker() { return specification_.moniker; }
        std::string& working_directory() { return specification_.working_directory; }


    public:
        explicit Application(Specification &&spec);
        ~Application();

        void run();

        void push_layer(Layer* layer);
        void push_overlay(Layer* layer);
    private:
        void runloop_();
        bool on_window_close_(const WindowCloseEvent& _);
    private:
        /// TEMP //////////////////////////////////////
        NativeWindow* window_;
        Swapchain* swapchain_;
        ///////////////////////////////////////////////


        inline static Application* instance_ = nullptr;
        IGraphicsContext* graphics_context_ = nullptr;

        renderer::RenderQueue render_queue_;
        performance::ThreadPool thread_pool_;

        std::atomic<bool> running_ = true, render_ = true;

        std::mutex render_lock_;
        std::condition_variable render_cond_;
        bool render_late_over_ = false;

        LayerStack layers_;
        Specification specification_;
    };

    Application* CreateApplication(Application::CommandLineArgs args);
}

#define INSTANCE Application::instance()
