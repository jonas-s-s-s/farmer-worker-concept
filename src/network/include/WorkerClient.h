#pragma once
#include <iostream>
#include <chrono>
#include <complex.h>
#include <random>
#include <thread>

#include "FarmerBinaries.h"
#include "FarmerData.h"
#include "msgpack23.h"
#include "MsgType.h"
#include "WorkerResults.h"
#include "zmq.hpp"
#include "zmq_addon.hpp"

struct WorkerHandlers
{
    std::function<void(const FarmerData& data)> saveData;
    std::function<bool(const std::string& problemGUID)> hasBinaries;
    std::function<WorkerResults(const std::string& solverID)> doWork;
    std::function<void(const FarmerBinaries& binaries)> saveBinaries;
};


enum class WorkerState
{
    IDLE,
    WORKING,
};

class WorkerClient
{
    zmq::context_t _ctx;
    zmq::socket_t _workerSocket;
    std::string _workerId;

    WorkerHandlers _workerHandlers;

    // With this we can check multiple sockets for events in a callback-style syntax
    zmq::active_poller_t _poller;

    // Perform all work on this thread
    std::thread _workerThread;
    zmq::socket_t _threadSocket;

    WorkerState _myState = WorkerState::IDLE;

    static std::string _generate_worker_id();

    std::tuple<MsgType, std::vector<std::byte>> _receive();

    template <typename Packable>
    void _send(MsgType type, const Packable& payload);

    void _send(MsgType type);

    void _send(MsgType type, const std::vector<std::byte>& payload);


    void _handleWorkerSocketMsg();
    void _handleThreadSocketMsg();

    void _start_worker_thread(const std::string& solverID);

public:
    explicit WorkerClient(const std::string& farmerAddress, const WorkerHandlers& workerHandlers);

    void client_loop();
};

template <typename Packable>
void WorkerClient::_send(MsgType type, const Packable& payload)
{
    std::vector<std::byte> serialized;
    msgpack23::pack(std::back_inserter(serialized), payload);

    const int typeInt = static_cast<int>(type);
    _workerSocket.send(zmq::buffer(&typeInt, sizeof(typeInt)), zmq::send_flags::sndmore);
    _workerSocket.send(zmq::buffer(serialized), zmq::send_flags::none);
}
