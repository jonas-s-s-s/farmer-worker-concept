#pragma once
#include <string>
#include <vector>

#include "FarmerServer.h"

class Farmer
{
FarmerServer _farmerServer;

public:
Farmer(const std::string& farmerAddress): _farmerServer(farmerAddress)
{
}

void run();

};
