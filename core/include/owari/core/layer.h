// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include <string>

#include "timestep.h"
#include "owari/events/event.h"
#include "owari/renderer/render-queue.h"


struct ImDrawData;

namespace owari
{

    class OWARI_API Layer
    {
    public:
        explicit Layer(const std::string& name = "unknown layer"): name_(name) {}
        virtual ~Layer() = default;

        virtual void on_attach() {}
        virtual void on_detach() {}


        virtual void on_fixed_update() {}

        virtual void on_update(Timestep deltaTime) {}
        virtual void on_late_update() {}

        virtual void on_render(renderer::RenderPack &render_pack) {}
        virtual void on_late_render(renderer::RenderPack &render_pack) {}


        virtual void on_imgui_update() {}
        virtual void on_event(Event& event) {}

        const std::string& get_name() const { return name_; }
    protected:
        std::string name_;

    };


    class OWARI_API LayerStack
    {
    public:
        LayerStack();
        ~LayerStack();

        void push_layer(Layer* layer);
        void push_overlay(Layer* overlay);
        void pop_layer(const Layer* layer);
        void pop_overlay(const Layer* overlay);

        std::vector<Layer*>::iterator begin() { return layers_.begin(); }
        std::vector<Layer*>::iterator end() { return layers_.end(); }
        std::vector<Layer*>::reverse_iterator rbegin() { return layers_.rbegin(); }
        std::vector<Layer*>::reverse_iterator rend() { return layers_.rend(); }
    private:
        std::vector<Layer*> layers_;
        unsigned int layer_insert_index_ = 0;
    };

}
