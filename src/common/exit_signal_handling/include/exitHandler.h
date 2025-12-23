#pragma once
#include "ctrl-c.h"

namespace exitHandler
{
    extern bool interrupted;

    static bool _handleExitSignal(CtrlCLibrary::CtrlSignal signal);

    void initialize();
}
