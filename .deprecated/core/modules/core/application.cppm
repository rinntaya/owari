// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

export module owari.core.application;
import std;

namespace owari
{
    export class Application
    {
    public:
        struct CommandLineArgs
        {
            int count = 0;
            char **args = nullptr;

            const char* operator[](const int index) const
            {
                return args[index];
            }
        };

        struct Specification
        {
            std::string name = "Owariaishite / 妄想と奇跡が共存していた";
            std::string working_directory{};
            CommandLineArgs command_line_args;
        };

    public:
        explicit Application(Specification &&spec);
        ~Application();

        void runloop();

    private:
        Specification specification_;
    };

    export Application* CreateApplication(Application::CommandLineArgs args);
}
