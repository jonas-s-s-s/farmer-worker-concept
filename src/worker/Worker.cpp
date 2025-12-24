#include "Worker.h"

#include <iostream>

void Worker::_saveBinaries(const FarmerBinaries& binaries)
{
    std::cout << "Saving FarmerBinaries..." << std::endl;

    // TODO: Save binary files to filesystem
    _storedBinaries.emplace(binaries.problemGUID);
}

void Worker::_saveData(const FarmerData& data)
{
    std::cout << "Saving FarmerData..." << std::endl;

    _dataStore.emplace(data.solverID, data);
}

bool Worker::_hasBinaries(const std::string& problemGUID)
{
    return _storedBinaries.contains(problemGUID);
}

WorkerResults Worker::_doWork(const std::string& solverID)
{
    // Here we can:
    // 1) Get data from _dataStore by solverID
    // 2) Get binaries by problemGUID (inside FarmerData)

    std::cout << "Doing work..." << std::endl;

    // Simulate work
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    std::vector<double> results;
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution dist(0.0, 100.0);

    for (int i = 0; i < 10; ++i)
    {
        results.push_back(dist(rng));
    }

    return WorkerResults(results);
}

void Worker::run()
{
    std::cout << "Running Worker..." << std::endl;
    for (;;)
    {
        _workerServer.client_loop();
    }
}
