#pragma once
#include <iostream>
#include <chrono>
#include <random>

#include "zmq.hpp"



class WorkerServer
{
    zmq::context_t ctx;
    zmq::socket_t _workerSocket;
    std::string _workerId;

    static std::string _generate_worker_id();
public:
    WorkerServer(const std::string& farmerAddress);

    void server_loop();
};
