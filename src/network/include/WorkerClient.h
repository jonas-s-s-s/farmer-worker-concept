#pragma once
#include <iostream>
#include <chrono>
#include <complex.h>
#include <random>
#include <thread>

#include "msgpack23.h"
#include "MsgType.h"
#include "zmq.hpp"
#include "zmq_addon.hpp"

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


    void _handleWorkerSocketMsg();
    void _handleThreadSocketMsg();

public:
    explicit WorkerClient(const std::string& farmerAddress);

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