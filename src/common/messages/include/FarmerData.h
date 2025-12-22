#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "msgpack23.h"

struct FarmerData
{
    std::string solverID;
    std::string problemGUID;
    std::vector<double> population;
    std::unordered_map<std::string, std::vector<std::byte>> binary;

    template<typename T>
    void pack(T &packer) const {
        packer(solverID, problemGUID, population, binary);
    }

    template<typename T>
    void unpack(T &unpacker) {
        unpacker(solverID, problemGUID, population, binary);
    }
};
