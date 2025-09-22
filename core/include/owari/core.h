// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once


// ---  ------------------------------
///// Macro Define ///////////////////////////////////////////////
#include "core/platform.h"

#ifndef OWARI_API
#define OWARI_API
#endif

#ifdef _AT_DEBUG
    #if defined(AT_PLATFORM_WINDOWS)
        #define AT_DEBUGBREAK() __debugbreak()
    #elif defined(AT_PLATFORM_LINUX)
        #include <signal.h>
        #define AT_DEBUGBREAK() raise(SIGTRAP)
    #else
        #error "Platform doesn't support debugbreak yet!"
    #endif
    #define AT_ENABLE_ASSERTS
#else
    #define AT_DEBUGBREAK()
#endif

#define AT_EXPAND_MACRO(x) x
#define AT_STRINGIFY_MACRO(x) #x
#include "core/assert.h"
///////////////////////////////////////////////////////////////////


#include <memory>

#define AT_BIND_EVENT_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }


/**
 * @namespace owari
 *
 * @brief Core namespace for the library
 * @details Contains all primary modules, including rendering, input handling, event system ...
 */
namespace owari
{

    template<typename T>
     using Scope = std::unique_ptr<T>;

    template<typename T, typename... Args>
    constexpr Scope<T> CreateScope(Args&&... args)
    {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    using Ref = std::shared_ptr<T>;

    template<typename T, typename... Args>
    constexpr Ref<T> CreateRef(Args&&... args)
    {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }

}