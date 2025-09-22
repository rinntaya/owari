// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "owari/renderer/render-pack.h"
#include "owari/renderer/render-queue.h"

namespace owari::renderer
{
    RenderPack::Handle::~Handle()
    {
        if (context_) context_->release(pack_ptr_);
    }
}
