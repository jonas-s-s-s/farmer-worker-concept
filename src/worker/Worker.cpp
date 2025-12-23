#include "Worker.h"

#include <iostream>

WorkerResults Worker::_doWork(const FarmerData& data)
{
    return WorkerResults({10,20,30,40,50});
}

void Worker::run()
{
    std::cout << "Running Worker..." << std::endl;
    for (;;)
    {
        _workerServer.client_loop();
    }
}
