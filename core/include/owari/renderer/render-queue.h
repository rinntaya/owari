// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include <mutex>
#include <queue>

#include "render-pack.h"

namespace owari::renderer
{


    class RenderQueue
    {
    public:
        explicit RenderQueue(uint32_t pack_count);
        ~RenderQueue();

        RenderPack& acquire_next_queue();
        void submit();
        RenderPack::Handle request();

    // private:
        friend class Application;


        friend class RenderPack::Handle;
        std::vector<RenderPack> packs_;
        uint32_t pack_count_;
        std::mutex mutex_;
        std::condition_variable cv_read_, cv_write_;
        std::queue<size_t> free_indices_, pending_indices_;
        size_t current_write_ = -1;

        void release(RenderPack *pack_ptr);
    };

}
