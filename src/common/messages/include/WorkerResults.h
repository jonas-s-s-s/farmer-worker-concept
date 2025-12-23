#pragma once
#include <vector>

struct WorkerResults
{
    std::vector<double> population;

    template<typename T>
    void pack(T &packer) const {
        packer(population);
    }

    template<typename T>
    void unpack(T &unpacker) {
        unpacker(population);
    }
};
