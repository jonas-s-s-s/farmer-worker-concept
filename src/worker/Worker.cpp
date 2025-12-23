#include "Worker.h"

#include <iostream>

void Worker::run()
{
    std::cout << "Running Worker..." << std::endl;
    for (;;)
    {
        _workerServer.server_loop();
        break;
    }
}
