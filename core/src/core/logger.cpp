// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#include "owari/core/logger.h"



namespace owari
{
    void Log::init()
    {
        spdlog::set_pattern("%T [%^%l%$] %n: %^%v%$");
        // spdlog::set_pattern(
        //     "%H:%M:%S.%e "   // 年-月-日 时:分:秒.毫秒
        //     "[%n:%^%l%$] "                 // 日志等级，带颜色
        //     "[thread %t] "               // 线程ID
        //     "%v"                         // 日志消息
        // );
        spdlog::set_level(spdlog::level::trace);
    }


}
