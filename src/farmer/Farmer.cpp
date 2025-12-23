#include "Farmer.h"

#include <iostream>

FarmerData Farmer::_handleWorkRequest(const std::string& workerId)
{
    std::cout << "Handling " << workerId << " work request..." << std::endl;
    return FarmerData{"SOLVER_ID", "PROBLEM_GUID", {1, 2, 3, 4, 5}, {{"a", {}}, {"b", {}}}};
}

void Farmer::_handleWorkerResults(const std::string& workerId, const WorkerResults& results)
{
    std::cout << "Handling worker results from: " << workerId << std::endl;
    std::cout << "{";
    for (const auto& result : results.population)
    {
        std::cout << result << ", ";
    }
    std::cout << "}" << std::endl;
}

void Farmer::run()
{
    std::cout << "Running Farmer..." << std::endl;

    for (;;)
    {
        _farmerServer.server_loop();
    }

}
