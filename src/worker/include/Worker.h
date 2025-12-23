#pragma once
#include "WorkerClient.h"

class Worker
{
    WorkerClient _workerServer;

public:
    explicit Worker(const std::string& farmerAddress) : _workerServer(farmerAddress)
    {
    };


    void run();
};
