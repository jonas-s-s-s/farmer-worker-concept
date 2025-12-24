#pragma once
#include <unordered_set>

#include "WorkerClient.h"

class Worker
{
    std::unordered_map<std::string, FarmerData> _dataStore;
    std::unordered_set<std::string> _storedBinaries;

    WorkerClient _workerServer;

    void _saveBinaries(const FarmerBinaries& binaries);

    void _saveData(const FarmerData& data);

    bool _hasBinaries(const std::string& problemGUID);

    WorkerResults _doWork(const std::string& solverID);

public:
    explicit Worker(const std::string& farmerAddress) : _workerServer(farmerAddress, WorkerHandlers(
                                                                          [this](const FarmerData& data)
                                                                          {
                                                                              _saveData(data);
                                                                          },
                                                                          [this](const std::string& problemGUID)
                                                                          {
                                                                              return _hasBinaries(problemGUID);
                                                                          },

                                                                          [this](const std::string& solverID)
                                                                          {
                                                                              return _doWork(solverID);
                                                                          },
                                                                          [this](const FarmerBinaries& binaries)
                                                                          {
                                                                              _saveBinaries(binaries);
                                                                          }
                                                                          ))
    {
    }


    void run();
};
