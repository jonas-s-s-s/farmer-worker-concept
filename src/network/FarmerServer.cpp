#include "FarmerServer.h"

#include "FarmerData.h"
#include "msgpack23.h"
#include "MsgType.h"

std::tuple<std::string, MsgType, std::vector<std::byte>> FarmerServer::_receive()
{
    zmq::message_t identity;
    zmq::message_t typeMsg;
    zmq::message_t payloadMsg;

    // No-discard
    const auto r0 = _farmerSocket.recv(identity);
    const auto r1 = _farmerSocket.recv(typeMsg);
    const auto r2 = _farmerSocket.recv(payloadMsg);

    // Identification of the message
    int type;
    std::memcpy(&type, typeMsg.data(), sizeof(type));

    // The serialized message object
    std::vector payloadBinary(
        static_cast<std::byte*>(payloadMsg.data()),
        static_cast<std::byte*>(payloadMsg.data()) + payloadMsg.size()
    );

    return {identity.to_string(), static_cast<MsgType>(type), payloadBinary};
}

void FarmerServer::_send(const std::string& workerId, MsgType type)
{
    const int typeInt = static_cast<int>(type);
    _farmerSocket.send(zmq::buffer(workerId), zmq::send_flags::sndmore);
    _farmerSocket.send(zmq::buffer(&typeInt, sizeof(typeInt)), zmq::send_flags::sndmore);
    _farmerSocket.send(zmq::buffer(""), zmq::send_flags::none);
}

FarmerServer::FarmerServer(const std::string& farmerAddress) : _farmerSocket{ctx, zmq::socket_type::router}
{
    _farmerSocket.bind(farmerAddress);
}

void FarmerServer::server_loop()
{
    auto [workerId, type, binary] = _receive();

    // process incoming message
    std::cout << "From " << workerId << " Type: " << static_cast<int>(type) << std::endl;


    // server may reply now or later, or not at all
    FarmerData a{"SOLVER_ID", "PROBLEM_GUID", {1, 2, 3, 4, 5}, {{"a", {}}, {"b", {}}}};
    _send(workerId, type, a);

}
