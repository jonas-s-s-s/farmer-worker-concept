#pragma once
#include <iostream>

#include "zmq.hpp"

class FarmerServer
{
    zmq::context_t ctx;
    zmq::socket_t _farmerSocket;

public:
    explicit FarmerServer(const std::string& farmerAddress);

    void server_loop();
};
