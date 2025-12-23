#pragma once
#include "WorkerClient.h"

struct WorkerStatus
{
    WorkerState state;

    template<typename T>
    void pack(T &packer) const {
        packer(state);
    }

    template<typename T>
    void unpack(T &unpacker) {
        unpacker(state);
    }
};
