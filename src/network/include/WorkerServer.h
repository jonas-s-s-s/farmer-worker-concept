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
    WorkerServer(const std::string& farmerAddress) :
          _workerSocket(ctx, zmq::socket_type::dealer)
    {
        // set this worker's identifier
        _workerId = _generate_worker_id();
        _workerSocket.set(zmq::sockopt::routing_id, _workerId);

        _workerSocket.connect(farmerAddress);
    }

    void server_loop()
    {
        // send whenever you want
        _workerSocket.send(zmq::buffer("hello server"), zmq::send_flags::none);

        // receive whenever server sends
        zmq::message_t reply;
        _workerSocket.recv(reply);
    }

};
