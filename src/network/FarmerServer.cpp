#include "FarmerServer.h"

#include "FarmerData.h"
#include "MsgType.h"

FarmerServer::FarmerServer(const std::string& farmerAddress) : _farmerSocket{ctx, zmq::socket_type::router}
{
    _farmerSocket.bind(farmerAddress);
}

void FarmerServer::server_loop()
{
    zmq::message_t identity;
    zmq::message_t type;
    zmq::message_t payload;

    _farmerSocket.recv(identity);
    _farmerSocket.recv(type);
    _farmerSocket.recv(payload);

    std::string client_id(
        static_cast<char*>(identity.data()), identity.size()
    );

    int msgIntReceived;
    std::memcpy(&msgIntReceived, type.data(), sizeof(msgIntReceived));
    MsgType msgReceived = static_cast<MsgType>(msgIntReceived);

    std::string msg(
        static_cast<char*>(payload.data()), payload.size()
    );

    // process incoming message
    std::cout << "From " << client_id << " Type: " << static_cast<int>(msgReceived) << ": " << msg << std::endl;

















    // server may reply now or later, or not at all
    FarmerData a{"SOLVER_ID", "PROBLEM_GUID", {1, 2, 3, 4, 5}, {{"a", {}}, {"b", {}}}};


    _farmerSocket.send(zmq::buffer(client_id), zmq::send_flags::sndmore);
    MsgType msgr = MsgType::FARMER_DATA;
    int msgrInt = static_cast<int>(msgr);
    _farmerSocket.send(zmq::buffer(&msgrInt, sizeof(msgrInt)), zmq::send_flags::sndmore);



    std::vector<std::byte> data{};
    auto const inserter = std::back_insert_iterator(data);
    msgpack23::pack(inserter, a);



    _farmerSocket.send(zmq::buffer(data), zmq::send_flags::none);
}
