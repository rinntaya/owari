// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once


namespace owari
{
    struct ImDrawDataOwned;
}

struct ImDrawData;

namespace owari::renderer
{
    class RenderQueue;

    class RenderPack
    {
    public:
        class Handle {
        public:
            Handle(RenderPack* buf, const size_t index, RenderQueue* parent)
                : pack_ptr_(buf), pack_index_(index), context_(parent) {}
            ~Handle();
            RenderPack* get() const { return pack_ptr_; }
            RenderPack* operator->() const { return pack_ptr_; }
            RenderPack& operator*() const { return *pack_ptr_; }
        private:
            RenderPack* pack_ptr_;
            size_t pack_index_;
            RenderQueue* context_;
        };
    public:
        ImDrawDataOwned *im_draw_data_owned;

        void clear() { im_draw_data_owned = nullptr; }
    private:
        friend class RenderQueue;
    };
}
