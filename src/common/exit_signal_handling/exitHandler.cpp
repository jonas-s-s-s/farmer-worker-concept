#include "exitHandler.h"

#include <iostream>
#include <ostream>

#include "ctrl-c.h"

namespace exitHandler
{
    bool interrupted = false;

    bool _handleExitSignal(CtrlCLibrary::CtrlSignal signal)
    {
        std::cout << "EXITING..." << std::endl;
        interrupted = true;
        return true;
    }

    void initialize()
    {
        CtrlCLibrary::SetCtrlCHandler(_handleExitSignal);
    }
}

