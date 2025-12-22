#pragma once
#include <iostream>

#include "zmq.hpp"

class FarmerServer
{
    zmq::context_t ctx;
    zmq::socket_t _farmerSocket;

public:
    explicit FarmerServer(const std::string& farmerAddress): _farmerSocket{ctx, zmq::socket_type::router}
    {
        _farmerSocket.bind(farmerAddress);
    }

    void server_loop()
    {
        zmq::message_t identity;
        zmq::message_t payload;

        _farmerSocket.recv(identity);
        _farmerSocket.recv(payload);

        std::string client_id(
            static_cast<char*>(identity.data()), identity.size()
        );

        std::string msg(
            static_cast<char*>(payload.data()), payload.size()
        );

        // process incoming message
        std::cout << "From " << client_id << ": " << msg << std::endl;

        // server may reply now or later, or not at all
    }
};
