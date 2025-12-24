#pragma once
#include <string>

struct BinariesRequest
{
    std::string solverID;
    std::string problemGUID;

    template <typename T>
    void pack(T& packer) const
    {
        packer(solverID, problemGUID);
    }

    template <typename T>
    void unpack(T& unpacker)
    {
        unpacker(solverID, problemGUID);
    }
};
