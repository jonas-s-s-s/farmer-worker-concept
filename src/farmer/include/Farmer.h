#pragma once
#include <string>
#include <vector>

class Farmer
{
std::vector<std::string> _workerIps;
unsigned short _farmerPort;

public:
Farmer(const unsigned short farmer_port,const std::vector<std::string>& worker_ips)
    : _workerIps(worker_ips),
      _farmerPort(farmer_port)
{
}

void run();

};
