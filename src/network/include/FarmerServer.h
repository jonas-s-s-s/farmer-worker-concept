#pragma once
#include <complex.h>
#include <functional>
#include <iostream>

#include "FarmerData.h"
#include "msgpack23.h"
#include "MsgType.h"
#include "WorkerResults.h"
#include "zmq.hpp"

/**
 * - Farmer provides handler functions to the FarmerServer
 * - FarmerServer is supposed to handle only networking logic, nothing else
 * - The actual application functionality is provided by the Farmer via these callbacks
 */
struct FarmerHandlers
{
    std::function<FarmerData(const std::string& workerId)> workRequest;
    std::function<void(const std::string& workerId, const WorkerResults& results)> workerResults;
};

class FarmerServer
{
    zmq::context_t _ctx;
    zmq::socket_t _farmerSocket;

    FarmerHandlers _farmerHandlers;

    /**
     * Receives a message from one of the workers
     * @return Tuple of: {workerId, msgType, payload}
     */
    std::tuple<std::string, MsgType, std::vector<std::byte>> _receive();

    /**
     * Sends a message to a worker, automatically serializes the payload
     * @tparam Packable Object that can be serialized
     * @param workerId Worker's ID, as obtained by the _receive() function
     * @param type Type of the message
     * @param payload Serializable payload of this message
     */
    template <typename Packable>
    void _send(const std::string& workerId, MsgType type, const Packable& payload);

    /**
     * For sending messages with no payload
     * Sends empty string payload, doesn't matter that it cannot be deserialized, as no deserialization is done
     */
    void _send(const std::string& workerId, MsgType type);

public:
    explicit FarmerServer(const std::string& farmerAddress, FarmerHandlers farmerHandlers);

    void server_loop();
};

template <typename Packable>
void FarmerServer::_send(const std::string& workerId, MsgType type, const Packable& payload)
{
    std::vector<std::byte> serialized;
    msgpack23::pack(std::back_inserter(serialized), payload);

    const int typeInt = static_cast<int>(type);
    _farmerSocket.send(zmq::buffer(workerId), zmq::send_flags::sndmore);
    _farmerSocket.send(zmq::buffer(&typeInt, sizeof(typeInt)), zmq::send_flags::sndmore);
    _farmerSocket.send(zmq::buffer(serialized), zmq::send_flags::none);
}
