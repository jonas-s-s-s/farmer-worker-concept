#pragma once
#include <string>
#include <unordered_map>
#include <vector>

struct FarmerData
{
    std::string solverID;
    std::string problemGUID;
    std::vector<double> population;

    template<typename T>
    void pack(T &packer) const {
        packer(solverID, problemGUID, population);
    }

    template<typename T>
    void unpack(T &unpacker) {
        unpacker(solverID, problemGUID, population);
    }
};
