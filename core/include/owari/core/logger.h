// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once
#include <memory>
#include <format>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>


namespace spdlog
{
    class logger;
}

namespace owari
{


    class OWARI_API Log
    {
    public:
        enum Target { OWA, APP, LUA };

        static const std::string& TargetToString(Target &&t)
        {
            static const std::string app_name = [] {
                // 延迟获取 moniker，避免静态初始化顺序问题
                if (INSTANCE && INSTANCE->moniker().data())
                    return std::string(INSTANCE->moniker().data());
                return std::string("APP");
            }();

            static const std::string owa_name = "CORE";
            static const std::string lua_name = "LUA";
            static const std::string unknown_name = "Unknown";

            switch (t)
            {
                case APP: return app_name;
                case LUA: return lua_name;
                case OWA: return owa_name;
                default: return unknown_name;
            }
        }

    public:
        static void init();
    };

    /**
     * @brief Global logger class, all static method, to package spdlog
     *
     * @details Use all lowercase names for global tool classes
     */
    template<Log::Target T>
    struct OWARI_API log
    {
        static Ref<spdlog::logger>& get()
        {
            static Ref<spdlog::logger> logger =  [] {
                auto logger_ptr = spdlog::stdout_color_mt(std::string(Log::TargetToString(T)));
                return logger_ptr;
            }();
            return logger;
        }

#define TOOL_MACRO(x) \
        template<typename... Args>\
        static void x(fmt::format_string<Args...> fmt, Args&&... args) { get()->x(fmt, std::forward<Args>(args)...); }

#include "loglevel.inc"
#undef TOOL_MACRO

    };

}
