#pragma once
#include "WorkerClient.h"

class Worker
{
    WorkerClient _workerServer;

    WorkerResults _doWork(const FarmerData& data);

public:
    explicit Worker(const std::string& farmerAddress) : _workerServer(farmerAddress, WorkerHandlers(
                                                                          [this](const FarmerData& data)
                                                                          {
                                                                              return _doWork(data);
                                                                          }))
    {
    };


    void run();
};
