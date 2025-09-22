// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include "owari/core.h"


namespace owari
{
    class NativeWindow;


    class Swapchain
    {
    public:
        virtual ~Swapchain() = default;

        virtual void init() = 0;


        virtual uint32_t get_width() const = 0;
        virtual uint32_t get_height() const = 0;
    };

}
