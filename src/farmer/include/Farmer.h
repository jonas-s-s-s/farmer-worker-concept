#pragma once
#include <string>
#include <vector>

#include "FarmerServer.h"

class Farmer
{
    FarmerServer _farmerServer;

    FarmerData _handleWorkRequest(const std::string& workerId);
    void _handleWorkerResults(const std::string& workerId, const WorkerResults& results);

public:
    explicit Farmer(const std::string& farmerAddress) : _farmerServer(farmerAddress,
                                                                      FarmerHandlers{
                                                                          [this](const std::string& id)
                                                                          {
                                                                              return _handleWorkRequest(id);
                                                                          },
                                                                          [this](const std::string& id,
                                                                          const WorkerResults& results)
                                                                          {
                                                                              _handleWorkerResults(id, results);
                                                                          },
                                                                      })
    {
    }

    void run();
};
