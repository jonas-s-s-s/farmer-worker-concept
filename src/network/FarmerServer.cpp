#include "FarmerServer.h"

#include <utility>

#include "BinariesRequest.h"
#include "FarmerBinaries.h"
#include "FarmerData.h"
#include "msgpack23.h"
#include "MsgType.h"
#include "WorkerStatus.h"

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

FarmerServer::FarmerServer(const std::string& farmerAddress, FarmerHandlers farmerHandlers) :
    _farmerSocket{_ctx, zmq::socket_type::router}, _farmerHandlers(std::move(farmerHandlers))
{
    _farmerSocket.bind(farmerAddress);
}

void FarmerServer::server_loop()
{
    auto [workerId, type, binary] = _receive();

    // Incoming message
    std::cout << "[" << msg_type_to_string(type) << "] from: " << workerId << std::endl;

    // Determine farmer's action depending on the message type
    switch (type)
    {
    case MsgType::WORK_REQUEST:

        // TODO: Implement waiting for all worker results here
        _send(workerId, MsgType::FARMER_DATA, _farmerHandlers.workRequest(workerId));

        // Ask worker for status
        //_send(workerId, MsgType::WORKER_STATUS_REQUEST);
        break;
    case MsgType::WORKER_RESULTS:
        _farmerHandlers.workerResults(workerId, msgpack23::unpack<WorkerResults>(binary));

        // Shut down worker
        //_send(workerId, MsgType::HARD_SHUTDOWN);
        break;
    case MsgType::BINARIES_REQUEST:
        {
            const auto binRequest = msgpack23::unpack<BinariesRequest>(binary);
            // TODO: Add handler to get real binaries from filesystem
            _send(workerId, MsgType::FARMER_BINARIES, FarmerBinaries(binRequest.solverID, binRequest.problemGUID, {{"A", {}}, {"B", {}}}));
        }
        break;
    case MsgType::WORKER_STATUS_RESPONSE:
        {
            const auto status = msgpack23::unpack<WorkerStatus>(binary);
            std::cout << "Worker " << workerId << " Status: " << static_cast<int>(status.state) << std::endl;
        }
        break;
    default:
        std::cerr << "WARNING: " << workerId << " sent unhandled message type: " << static_cast<int>(type) << std::endl;
    }
}
