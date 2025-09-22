#pragma once
#if _WIN32
#include <Windows.h>
#endif


// ----------------------------------
///// Entry Point /////////////////////////////////////////////////
// ReSharper disable once CppNonInlineFunctionDefinitionInHeaderFile
int main(const int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    owari::Log::init();
    owari::PlatformContext::init();

    const owari::Application::CommandLineArgs args
    {
        .count = argc,
        .args = argv
    };

    const auto app = owari::CreateApplication(args);
    app->run();

    delete app;

    owari::PlatformContext::shutdown();
}
///////////////////////////////////////////////////////////////////



#define OWARIAISHITE_APP(Moniker, AppClass) owari::Application* owari::CreateApplication(Application::CommandLineArgs args)\
{\
    owari::Application::Specification spec;\
    spec.moniker = Moniker;\
    spec.working_directory = "./";\
    spec.command_line_args = args;\
    return new AppClass(std::move(spec));\
}