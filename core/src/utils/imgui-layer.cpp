// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "owari/utils/imgui-layer.h"

#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"
#include "graphics/vulkan/vulkan_context.h"
#include "graphics/vulkan/vulkan_swapchain.h"

namespace owari
{
    ImguiLayer::ImguiLayer(IGraphicsContext &graphics_context, Swapchain &swapchain, NativeWindow &window)
        :draw_buffers_(3), graphics_context_(graphics_context), swapchain_(swapchain), window_(window)
    {
    }


    ImguiLayer::~ImguiLayer()
    {}

    void ImguiLayer::on_attach()
    {
        if (graphics_context_.graphics_api() != GraphicsAPI::Vulkan)
            AT_CORE_ASSERT(false, "Imgui layer now only support Vulkan (当然我们只有vulkan)")

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        io_ = &ImGui::GetIO();
        io_->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io_->ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io_->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

        // io.Fonts->AddFontFromMemoryTTF(&__gui_ttf, __gui_ttf_len, 16.0f);
        io_->Fonts->AddFontFromFileTTF("C:/Windows/Fonts/msyh.ttc", 16.0f);
        // ImFontConfig config;
        // config.MergeMode = true;
        // config.GlyphMinAdvanceX = 0.0f;


        const float main_scale = PlatformContext::get_scale_factor();

        ImGui::StyleColorsDark();

        ImGuiStyle& style = ImGui::GetStyle();
        style.ScaleAllSizes(main_scale);
        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
        style.FontScaleDpi = main_scale;
        // Set initial font scale. (using io.ConfigDpiScaleFonts=true makes this unnecessary. We leave both here for documentation purpose)
    #if GLFW_VERSION_MAJOR >= 3 && GLFW_VERSION_MINOR >= 3
        io.ConfigDpiScaleFonts = true;
        // [Experimental] Automatically overwrite style.FontScaleDpi in Begin() when Monitor DPI changes. This will scale fonts but _NOT_ scale sizes/padding for now.
        io.ConfigDpiScaleViewports = true; // [Experimental] Scale Dear ImGui and Platform Windows when Monitor DPI changes.
    #endif



        auto context = static_cast<vulkan::VulkanContext&>(graphics_context_);

        VkDescriptorPoolSize pool_sizes[] =
        {
            { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, IMGUI_IMPL_VULKAN_MINIMUM_IMAGE_SAMPLER_POOL_SIZE },
        };

        VkDescriptorPoolCreateInfo pool_info = {};
        pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        pool_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        pool_info.maxSets = 0;
        for (VkDescriptorPoolSize& pool_size : pool_sizes)
            pool_info.maxSets += pool_size.descriptorCount;
        pool_info.poolSizeCount = (uint32_t)IM_ARRAYSIZE(pool_sizes);
        pool_info.pPoolSizes = pool_sizes;
        VkDescriptorPool descriptor_pool = VK_NULL_HANDLE;
        vkCreateDescriptorPool(context.device_, &pool_info, nullptr, &descriptor_pool);

        ImGui_ImplVulkan_InitInfo init_info = {};
        init_info.Instance = context.instance_;
        init_info.PhysicalDevice = context.physical_device_;
        init_info.Device = context.device_;
        init_info.Queue = context.queue_master_;
        init_info.PipelineCache = VK_NULL_HANDLE;
        init_info.DescriptorPool = descriptor_pool;
        init_info.MinImageCount = 2;
        init_info.ImageCount = 3;
        init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        init_info.CheckVkResultFn = [](const VkResult err) {
            if (err != VK_SUCCESS) {
                log<Log::OWA>::error("[ImGUI] Vulkan error: {}", static_cast<int>(err));
            }
        };
        init_info.RenderPass = ((vulkan::VulkanSwapchain&)swapchain_).swapchain_render_pass;

        ImGui_ImplGlfw_InitForVulkan(static_cast<GLFWwindow *>(window_.native_handle()), true);
        ImGui_ImplVulkan_Init(&init_info);


    }

    void ImguiLayer::on_detach()
    {
        ImGui_ImplVulkan_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        // ImGui::DestroyContext();
    }

    void ImguiLayer::on_update(const Timestep deltaTime)
    {

        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplVulkan_NewFrame();
        io_->DeltaTime = deltaTime;
        ImGui::NewFrame();
    }


    ImDrawDataOwned& ImguiLayer::copy_from(const ImDrawData *src) {
        ImDrawDataOwned& target = draw_buffers_[draw_buffer_index_];
        target = ImDrawDataOwned::DeepCopy(src);
        draw_buffer_index_ = ++draw_buffer_index_ % draw_buffers_.size();
        return target;
    }

    void ImguiLayer::on_late_render(renderer::RenderPack &render_pack)
    {
        ImGui::Render();
        render_pack.im_draw_data_owned = &copy_from(ImGui::GetDrawData());

        ImGui::EndFrame();
        if (io_->ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
        }

    }

    void ImguiLayer::on_event(Event &event)
    {
        Layer::on_event(event);
    }
} // owari