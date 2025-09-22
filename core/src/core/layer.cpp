// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)


#include "owari/core/layer.h"

namespace owari
{
    LayerStack::LayerStack()
    {
    }

    LayerStack::~LayerStack()
    {
        for (Layer* layer : layers_) {
            layer->on_detach();
            delete layer;
        }
    }

    void LayerStack::push_layer(Layer *layer)
    {
        layers_.emplace(layers_.begin() + layer_insert_index_++, layer);
        layer->on_attach();
    }

    void LayerStack::push_overlay(Layer *overlay)
    {
        layers_.emplace_back(overlay);
        overlay->on_attach();
    }

    void LayerStack::pop_layer(const Layer *layer)
    {
        if (const auto it = std::ranges::find(layers_, layer); it != layers_.end())
        {
            (*it)->on_detach();
            delete *it;
            layers_.erase(it);
            layer_insert_index_--;
        }
    }

    void LayerStack::pop_overlay(const Layer *overlay)
    {
        auto it = std::find(layers_.begin() + layer_insert_index_, layers_.end(), overlay);
        if (it != layers_.end())
        {
            (*it)->on_detach();
            delete *it;
            layers_.erase(it);
        }
    }
}
