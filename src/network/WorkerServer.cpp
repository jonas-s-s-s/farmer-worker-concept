#include "WorkerServer.h"

#include "FarmerData.h"
#include "msgpack23.h"
#include "MsgType.h"

std::string WorkerServer::_generate_worker_id()
{
    auto t = std::chrono::steady_clock::now().time_since_epoch();
    int64_t ts = std::chrono::duration_cast<std::chrono::microseconds>(t).count();
    static std::mt19937_64 rng(std::random_device{}());
    return "worker_" + std::to_string(ts << 10 | std::uniform_int_distribution(0, 1023)(rng));
}

WorkerServer::WorkerServer(const std::string& farmerAddress):
    _workerSocket(ctx, zmq::socket_type::dealer)
{
    // set this worker's identifier
    _workerId = _generate_worker_id();
    _workerSocket.set(zmq::sockopt::routing_id, _workerId);

    _workerSocket.connect(farmerAddress);
}

void WorkerServer::server_loop()
{
    // send whenever you want
    MsgType msg = MsgType::WORK_REQUEST;
    int msgInt = static_cast<int>(msg);
    _workerSocket.send(zmq::buffer(&msgInt, sizeof(msgInt)), zmq::send_flags::sndmore);
    _workerSocket.send(zmq::buffer(""), zmq::send_flags::none);












    // receive whenever server sends
    zmq::message_t type;
    zmq::message_t payload;

    _workerSocket.recv(type);
    _workerSocket.recv(payload);



    std::vector<std::byte> payloadBinary(
        static_cast<std::byte*>(payload.data()),
        static_cast<std::byte*>(payload.data()) + payload.size()
    );

    int msgIntReceived;
    std::memcpy(&msgIntReceived, type.data(), sizeof(msgIntReceived));
    MsgType msgReceived = static_cast<MsgType>(msgIntReceived);

    auto obj = msgpack23::unpack<FarmerData>(payloadBinary);


}
