// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "owari/renderer/render-queue.h"

namespace owari::renderer
{
    RenderQueue::RenderQueue(const uint32_t pack_count)
        : packs_(pack_count), pack_count_(pack_count)
    {
        for (size_t i = 0; i < pack_count; ++i) free_indices_.push(i);
    }

    RenderQueue::~RenderQueue() = default;

    RenderPack& RenderQueue::acquire_next_queue()
    {
        std::unique_lock lock(mutex_);
        cv_write_.wait(lock, [this]{ return !free_indices_.empty(); });

        current_write_ = free_indices_.front();
        free_indices_.pop();
        return packs_[current_write_];
    }

    void RenderQueue::submit()
    {
        std::unique_lock lock(mutex_);

        pending_indices_.push(current_write_);
        cv_read_.notify_all();
    }

    RenderPack::Handle RenderQueue::request()
    {
        std::unique_lock lock(mutex_);
        cv_read_.wait(lock, [this]{ return !pending_indices_.empty(); });

        const size_t index = pending_indices_.front();
        pending_indices_.pop();
        return RenderPack::Handle(&packs_[index], index, this);
    }


    void RenderQueue::release(RenderPack *pack_ptr)
    {
        std::unique_lock lock(mutex_);
        pack_ptr->clear();

        const size_t index = pack_ptr - packs_.data();
        free_indices_.push(index);
        cv_write_.notify_one();
    }
}