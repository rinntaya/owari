
#include "owari.h"
#include "owari/entrypoint.h"

class Sandbox : public owari::Application
{
public:
    explicit Sandbox(Specification &&spec)
        :Application(std::move(spec))
    {

    }

};


OWARIAISHITE_APP("SandboxAPP", Sandbox);