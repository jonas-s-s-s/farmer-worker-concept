#include "WorkerClient.h"

#include "FarmerData.h"
#include "WorkerResults.h"
#include "msgpack23.h"
#include "MsgType.h"

#include <chrono>
#include <thread>


std::string WorkerClient::_generate_worker_id()
{
    // TODO: Is this good enough?
    auto t = std::chrono::steady_clock::now().time_since_epoch();
    int64_t ts = std::chrono::duration_cast<std::chrono::microseconds>(t).count();
    static std::mt19937_64 rng(std::random_device{}());
    return "worker_" + std::to_string(ts << 10 | std::uniform_int_distribution(0, 1023)(rng));
}

std::tuple<MsgType, std::vector<std::byte>> WorkerClient::_receive()
{
    zmq::message_t typeMsg;
    zmq::message_t payloadMsg;

    // No-discard
    const auto r1 = _workerSocket.recv(typeMsg);
    const auto r2 = _workerSocket.recv(payloadMsg);

    // Identification of the message
    int type;
    std::memcpy(&type, typeMsg.data(), sizeof(type));

    // The serialized message object
    std::vector payloadBinary(
        static_cast<std::byte*>(payloadMsg.data()),
        static_cast<std::byte*>(payloadMsg.data()) + payloadMsg.size()
    );

    return {static_cast<MsgType>(type), payloadBinary};
}

void WorkerClient::_send(MsgType type)
{
    const int typeInt = static_cast<int>(type);
    _workerSocket.send(zmq::buffer(&typeInt, sizeof(typeInt)), zmq::send_flags::sndmore);
    _workerSocket.send(zmq::buffer(""), zmq::send_flags::none);
}


WorkerClient::WorkerClient(const std::string& farmerAddress) :
    _workerSocket(_ctx, zmq::socket_type::dealer), _threadSocket(_ctx, zmq::socket_type::pair)
{
    // Set up callbacks for poller
    // _poller.add(_workerSocket, zmq::event_flags::pollout,
    //             [this](zmq::event_flags e)
    //             {
    //                 _handleWorkerSocketMsg();
    //             });
    //
    // _poller.add(_threadSocket, zmq::event_flags::pollin,
    //             [this](zmq::event_flags e)
    //             {
    //                 _handleThreadSocketMsg();
    //             });

    // Thread socket always listens on this address
    _threadSocket.bind("inproc://thread_socket");

    // By using this ID farmer can send messages to this worker
    _workerId = _generate_worker_id();
    _workerSocket.set(zmq::sockopt::routing_id, _workerId);
    _workerSocket.connect(farmerAddress);

    // // Send out initial work request to the farmer
    // _send(MsgType::WORK_REQUEST);
}

void WorkerClient::_handleWorkerSocketMsg()
{
    auto [type, binary] = _receive();

    switch (_myState)
    {
    case WorkerState::IDLE:
        // Handling messages if the worker is idle (no work thread)

        switch (type)
        {
        case MsgType::FARMER_DATA:
            {
                auto data = msgpack23::unpack<FarmerData>(binary);
                _myState = WorkerState::WORKING;
                _workerThread = std::thread(
                    [this, data]
                    {

                        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
                        std::cout << "Worker thread finished. " << std::endl;

                        zmq::socket_t xmitter(this->_ctx, zmq::socket_type::pair);
                        xmitter.connect("inproc://thread_socket");
                        xmitter.send(zmq::str_buffer("READY"), zmq::send_flags::none);

                    });
            }
            break;
        default: ;
        }

        break;
    case WorkerState::WORKING:
        // Handling messages if the worker is working (work thread running)

        break;
    default: ;
    }
}

void WorkerClient::_handleThreadSocketMsg()
{
    zmq::message_t msg;
    auto r = _threadSocket.recv(msg, zmq::recv_flags::none);

    // Send back WorkerResults
    _send(MsgType::WORKER_RESULTS, WorkerResults({3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}));

    _myState = WorkerState::IDLE;
    // Ask farmer for more work
    _send(MsgType::WORK_REQUEST);
}


void WorkerClient::client_loop()
{
    // Send out initial work request to the farmer
    _send(MsgType::WORK_REQUEST);

    auto [type, binary] = _receive();


   // _poller.wait(std::chrono::milliseconds{-1});
}
