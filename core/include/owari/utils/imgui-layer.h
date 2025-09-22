// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

#define IM_ASSERT(_EXPR) do { if(!(_EXPR)) __debugbreak(); } while(0)

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>

#include "owari/renderer/graphics-context.h"
#include "owari/core/layer.h"

namespace owari
{
    struct ImDrawDataOwned {
        ImDrawData draw_data{};
        std::vector<std::unique_ptr<ImDrawList>> storage; // 真正持有数据

        operator bool() const
        {
            return !storage.empty() && !draw_data.CmdLists.empty();
        }

        static ImDrawDataOwned DeepCopy(const ImDrawData* src) {
            ImDrawDataOwned copy;

            // 浅拷贝基础字段
            copy.draw_data = *src;

            // 清掉 CmdLists，我们会重建
            copy.draw_data.CmdLists.clear();
            copy.draw_data.CmdLists.reserve(src->CmdListsCount);

            copy.storage.reserve(src->CmdListsCount);

            for (int n = 0; n < src->CmdListsCount; n++) {
                const ImDrawList* src_list = src->CmdLists[n];

                // 创建新的 draw list
                auto new_list = std::make_unique<ImDrawList>(src_list->_Data);

                // 深拷贝三个 buffer
                new_list->CmdBuffer = src_list->CmdBuffer;
                new_list->IdxBuffer = src_list->IdxBuffer;
                new_list->VtxBuffer = src_list->VtxBuffer;

                // 放进存储，并把裸指针塞进 CmdLists
                copy.draw_data.CmdLists.push_back(new_list.get());
                copy.storage.push_back(std::move(new_list));
            }

            return copy;
        }
    };

    class ImguiLayer final : public Layer
    {
    public:
        explicit ImguiLayer(IGraphicsContext &graphics_context, Swapchain &swapchain, NativeWindow &window);
        ~ImguiLayer() override;
        void on_attach() override;
        void on_detach() override;
        void on_update(Timestep deltaTime) override;
        void on_late_render(renderer::RenderPack &render_pack) override;

        void on_imgui_update() override
        {
            ImGui::Begin("Hello");
            ImGui::Text("Vulkan + GLFW + ImGui!");
            ImGui::End();
            static bool show = true;
            if (show) ImGui::ShowDemoWindow(&show);
        }
        void on_event(Event &event) override;

    private:
        ImDrawDataOwned& copy_from(const ImDrawData *src);
        ImGuiIO *io_ = nullptr;

        std::vector<ImDrawDataOwned> draw_buffers_;
        uint32_t draw_buffer_index_ = 0;

        IGraphicsContext &graphics_context_;
        Swapchain &swapchain_;
        NativeWindow &window_;
    };
} // owari