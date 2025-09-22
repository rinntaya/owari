// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

export module owari.core.logger;
import <spdlog/spdlog.h>;
import <spdlog/sinks/stdout_color_sinks.h>;
import <string>;
import <memory>;
import <string_view>;

namespace owari
{


    export class log final
    {
    public:
        enum class Target
        {
            OWA,
            APP,
            LUA,
        };
    public:
        static void init()
        {
            spdlog::set_pattern("%^%T [%n:%l]: %v%$");
            spdlog::set_level(spdlog::level::trace);
            spdlog::debug("owari.core.logger initialized, {}", 1+1);
        }


#define TOOL_MICRO(x) template<typename... Args>\
        static void x(Args&&... args);
#include "loglevel.inc"


#undef TOOL_MICRO


#define TOOL_MICRO(x) template<const char* TARGET, typename... Args>\
static void x(Args&&... args);
#include "loglevel.inc"


#undef TOOL_MICRO


    private:
        template<const char* TARGET>
        static std::shared_ptr<spdlog::logger> get_logger()
        {
            static std::shared_ptr<spdlog::logger> logger = spdlog::stdout_color_mt(std::string(TARGET));
            return logger;
        }
    };



    export template<typename... Args>
    void log::trace(Args&&... args) { spdlog::trace(std::forward<Args>(args)...); }
    export template<typename... Args>
    void log::debug(Args&&... args) { spdlog::debug(std::forward<Args>(args)...); }
    export template<typename... Args>
    void log::info(Args&&... args) { spdlog::info(std::forward<Args>(args)...); }
    export template<typename... Args>
    void log::warn(Args&&... args) { spdlog::warn(std::forward<Args>(args)...); }
    export template<typename... Args>
    void log::error(Args&&... args) { spdlog::error(std::forward<Args>(args)...); }
    export template<typename... Args>
    void log::critical(Args&&... args) { spdlog::critical(std::forward<Args>(args)...); }

    // -------- TARGET 模板实现 --------
    export template<const char* TARGET, typename... Args>
    void log::trace(Args&&... args) { get_logger<TARGET>()->trace(std::forward<Args>(args)...); }

    export template<const char* TARGET, typename... Args>
    void log::debug(Args&&... args) { get_logger<TARGET>()->debug(std::forward<Args>(args)...); }

    export template<const char* TARGET, typename... Args>
    void log::info(Args&&... args) { get_logger<TARGET>()->info(std::forward<Args>(args)...); }

    export template<const char* TARGET, typename... Args>
    void log::warn(Args&&... args) { get_logger<TARGET>()->warn(std::forward<Args>(args)...); }

    export template<const char* TARGET, typename... Args>
    void log::error(Args&&... args) { get_logger<TARGET>()->error(std::forward<Args>(args)...); }

    export template<const char* TARGET, typename... Args>
    void log::critical(Args&&... args) { get_logger<TARGET>()->critical(std::forward<Args>(args)...); }


}
