// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "owari/core/application.h"

#include "imgui_impl_vulkan.h"
#include "GLFW/glfw3.h"
#include "graphics/vulkan/vulkan_swapchain.h"
#include "owari/platform/platform-context.h"

namespace owari
{

    Application::Application(Specification&& spec)
        :render_queue_(3), thread_pool_(8), specification_(std::move(spec))
    {
        AT_CORE_ASSERT(!instance_, "Application already exists!");
        instance_ = this;

        if (!specification_.working_directory.empty())
            std::filesystem::current_path(specification_.working_directory);


        graphics_context_ = IGraphicsContext::Create(this, GraphicsAPI::Vulkan);
        graphics_context_->init();

        window_ = PlatformContext::create_window(
            NativeWindow::Specification(specification_.moniker)
        );
        window_->set_event_callback([&](Event &event) {
            EventDispatcher dispatcher(event);
            dispatcher.dispatch<WindowCloseEvent>(AT_BIND_EVENT_FN(on_window_close_));

            for (auto it = layers_.rbegin(); it != layers_.rend(); ++it)
            {
                if (event.handled) break;
                (*it)->on_event(event);
            }
        });
        swapchain_ = graphics_context_->create_swapchain(*window_);

        push_overlay(new ImguiLayer(*graphics_context_, *swapchain_, *window_));
    }
    Application::~Application()
    {
        delete graphics_context_;
    }


    void Application::run()
    {

        std::thread thread([&] {

            auto context = (vulkan::VulkanContext*) graphics_context_;
            auto swapchain = (vulkan::VulkanSwapchain*) swapchain_;

            auto image_count = (uint32_t)swapchain->swapchain_images_.size();
            VkSemaphoreCreateInfo semaphore_create_info = {
                .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
            };
            std::vector<VkSemaphore> image_available_semaphores(image_count);
            for (auto &semaphore: image_available_semaphores)
                vkCreateSemaphore(context->device_, &semaphore_create_info, nullptr, &semaphore);

            std::vector<VkSemaphore> wait_semaphores(image_count);
            for (auto &semaphore: wait_semaphores)
                vkCreateSemaphore(context->device_, &semaphore_create_info, nullptr, &semaphore);


            VkFenceCreateInfo fence_create_info = {
                .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
                .flags = VK_FENCE_CREATE_SIGNALED_BIT
            };
            std::vector<VkFence> fences(image_count);
            for (auto &fence: fences)
                vkCreateFence(context->device_, &fence_create_info, nullptr, &fence);

            VkCommandPool command_pool;
            VkCommandPoolCreateInfo command_pool_create_info = {
                .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
                .queueFamilyIndex = 0
            };
            vkCreateCommandPool(context->device_, &command_pool_create_info, nullptr, &command_pool);

            std::vector<VkCommandBuffer> command_buffers(image_count);
            VkCommandBufferAllocateInfo allocate_info = {
                .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                .commandPool = command_pool,
                .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                .commandBufferCount = image_count
            };
            vkAllocateCommandBuffers(context->device_, &allocate_info, command_buffers.data());


            for (int index = 0; index < image_count; index++)
            {
                log<Log::OWA>::debug("Frame {} using semaphores: acquire={:#x}, wait={:#x}; fence: {:#x}",
                       index,
                       (size_t)(void*)image_available_semaphores[index],
                       (size_t)(void*)wait_semaphores[index],
                       (size_t)(void*)fences[index]
                );
            }


            uint32_t index = -1;
            uint32_t image_index = 0;
            while (render_)
            {
                log<Log::OWA>::debug("Waiting for a new image...");

                index = (index + 1) % image_count;
                renderer::RenderPack::Handle render_pack = render_queue_.request();

                vkWaitForFences(context->device_, 1, &fences[index], VK_TRUE, UINT64_MAX);
                vkResetFences(context->device_, 1, &fences[index]);


                image_index = swapchain->acquire_next_image(image_available_semaphores[index]);
                VkCommandBufferBeginInfo buffer_begin_info = {
                    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                    .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
                };
                vkBeginCommandBuffer(command_buffers[index], &buffer_begin_info);
                VkClearValue clear_color = { {{0.0f, 0.0f, 0.0f, 1.0f}} };
                VkRenderPassBeginInfo render_pass_info = {};
                render_pass_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
                render_pass_info.renderPass = swapchain->swapchain_render_pass;
                render_pass_info.framebuffer = swapchain->swapchain_framebuffers_[image_index];
                render_pass_info.renderArea.offset = {0, 0};
                render_pass_info.renderArea.extent = swapchain->swapchain_extent_;
                render_pass_info.clearValueCount = 1;
                render_pass_info.pClearValues = &clear_color;
                vkCmdBeginRenderPass(command_buffers[index], &render_pass_info, VK_SUBPASS_CONTENTS_INLINE);

                if (auto owned = render_pack->im_draw_data_owned; owned)
                    ImGui_ImplVulkan_RenderDrawData(&owned->draw_data, command_buffers[index]);

                vkCmdEndRenderPass(command_buffers[index]);
                vkEndCommandBuffer(command_buffers[index]);
                VkPipelineStageFlags waitDstStage_imageIsAvailable = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                VkSubmitInfo submit_info = {
                    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
                    .waitSemaphoreCount = 1,
                    .pWaitSemaphores = &image_available_semaphores[index],
                    .pWaitDstStageMask = &waitDstStage_imageIsAvailable,
                    .commandBufferCount = 1,
                    .pCommandBuffers = &command_buffers[index],
                    .signalSemaphoreCount = 1,
                    .pSignalSemaphores = &wait_semaphores[image_index]
                };

                auto r =
                vkQueueSubmit(context->queue_master_, 1, &submit_info, fences[index]);
                if (r != VK_SUCCESS) log<Log::OWA>::warn("{}", (int32_t)r);
                swapchain->present(image_index, wait_semaphores[image_index]);
            }


            std::unique_lock render_lock(render_lock_);
            render_late_over_ = true;
            render_lock.unlock();
            render_cond_.notify_all();

        });

        runloop_();
        thread.join();
    }


    static constexpr double kFixedDeltaTime = 1.0f / 60.0f;

    void Application::runloop_()
    {
        double unsimulation_time = 0.f;
        auto last_time = std::chrono::high_resolution_clock::now();

        while (running_)
        {
            log<Log::OWA>::debug("Running...");
            auto now = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> delta = now - last_time;
            last_time = now;

            const Timestep timestep = delta.count();

            unsimulation_time += timestep;
            while (unsimulation_time >= kFixedDeltaTime)
                for (Layer* layer: layers_) layer->on_fixed_update(),
                unsimulation_time -= kFixedDeltaTime;


            for (const auto layer : layers_) layer->on_update(timestep);

            renderer::RenderPack &render_pack = render_queue_.acquire_next_queue();
            for (const auto layer : layers_) layer->on_render(render_pack);
            for (const auto layer : layers_) layer->on_imgui_update();
            for (const auto layer : layers_) layer->on_late_render(render_pack);
            render_queue_.submit();

            for (const auto layer : layers_) layer->on_late_update();


            window_->on_update();
        }

    }

    void Application::push_layer(Layer *layer)
    {
        layers_.push_layer(layer);
    }

    void Application::push_overlay(Layer *layer)
    {
        layers_.push_overlay(layer);
    }

    bool Application::on_window_close_(const WindowCloseEvent& _)
    {
        // thread_pool_.enqueue([&] {
            render_ = false;

            std::unique_lock lock(render_lock_);
            render_cond_.wait(lock, [&] { return render_late_over_; });

            vkDeviceWaitIdle(static_cast<vulkan::VulkanContext*>(graphics_context_)->device_);
            running_ = false;
        // });
        return true;
    }
}
