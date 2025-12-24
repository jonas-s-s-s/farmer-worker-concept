#pragma once
#include <string>
#include <unordered_map>
#include <vector>

struct FarmerBinaries
{
    std::string solverID;
    std::string problemGUID;
    std::unordered_map<std::string, std::vector<std::byte>> binary;

    template <typename T>
    void pack(T& packer) const
    {
        packer(problemGUID, binary);
    }

    template <typename T>
    void unpack(T& unpacker)
    {
        unpacker(problemGUID, binary);
    }
};
