#include <iostream>

#include "exitHandler.h"
#include "Farmer.h"
#include "Worker.h"

int main(const int argc, char* argv[])
{
    const std::string farmer_address = "tcp://localhost:5000";

    // This sets exitHandler::interrupted to true if the process has received an exit signal
    exitHandler::initialize();

    if (argc >= 2 && argv[1] == std::string("-run-farmer"))
    {
        Farmer(farmer_address).run();
    }
    else
    {
        Worker(farmer_address).run();
    }
    return 0;
}
