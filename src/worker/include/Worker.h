#pragma once
#include "WorkerServer.h"

class Worker
{
    WorkerServer _workerServer;

public:
    explicit Worker(const std::string& farmerAddress) : _workerServer(farmerAddress)
    {
    };


    void run();
};
