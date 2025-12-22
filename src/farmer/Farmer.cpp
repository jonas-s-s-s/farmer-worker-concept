#include "Farmer.h"

#include <iostream>

void Farmer::run()
{
    std::cout << "Running Farmer..." << std::endl;

    for (;;)
    {
        _farmerServer.server_loop();
    }

}
