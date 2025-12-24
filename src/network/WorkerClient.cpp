#include "WorkerClient.h"

#include "FarmerData.h"
#include "WorkerResults.h"
#include "msgpack23.h"
#include "MsgType.h"

#include <chrono>
#include <thread>

#include "BinariesRequest.h"
#include "WorkerStatus.h"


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

void WorkerClient::_send(MsgType type, const std::vector<std::byte>& payload)
{
    const int typeInt = static_cast<int>(type);
    _workerSocket.send(zmq::buffer(&typeInt, sizeof(typeInt)), zmq::send_flags::sndmore);
    _workerSocket.send(zmq::buffer(payload), zmq::send_flags::none);
}


WorkerClient::WorkerClient(const std::string& farmerAddress, const WorkerHandlers& workerHandlers) :
    _workerSocket(_ctx, zmq::socket_type::dealer), _workerHandlers(workerHandlers),
    _threadSocket(_ctx, zmq::socket_type::pair)
{
    //Set up callbacks for poller
    _poller.add(_workerSocket, zmq::event_flags::pollin,
                [this](zmq::event_flags e)
                {
                    _handleWorkerSocketMsg();
                });

    _poller.add(_threadSocket, zmq::event_flags::pollin,
                [this](zmq::event_flags e)
                {
                    _handleThreadSocketMsg();
                });

    // Thread socket always listens on this address
    _threadSocket.bind("inproc://thread_socket");

    // By using this ID farmer can send messages to this worker
    _workerId = _generate_worker_id();
    _workerSocket.set(zmq::sockopt::routing_id, _workerId);
    _workerSocket.connect(farmerAddress);

    // Send out initial work request to the farmer
    _send(MsgType::WORK_REQUEST);
}

void WorkerClient::_start_worker_thread(const std::string& solverID)
{
    _myState = WorkerState::WORKING;
    _workerThread = std::thread(
        [this, solverID]()
        {
            const auto result = _workerHandlers.doWork(solverID);
            std::vector<std::byte> serialized;
            msgpack23::pack(std::back_inserter(serialized), result);

            // Pass serialized results back to main thread (ZeroMQ "recommended" way)
            zmq::socket_t output(this->_ctx, zmq::socket_type::pair);
            output.connect("inproc://thread_socket");
            output.send(zmq::buffer(serialized), zmq::send_flags::none);

            std::cout << "Worker thread finished. " << std::endl;
        });
}

void WorkerClient::_handleWorkerSocketMsg()
{
    auto [type, binary] = _receive();

    // 1) Handle messages which don't depend on worker state
    //######################################################
    switch (type)
    {
    case MsgType::WORKER_STATUS_REQUEST:
        _send(MsgType::WORKER_STATUS_RESPONSE, WorkerStatus(_myState));
        return;
    case MsgType::HARD_SHUTDOWN:
        // There is no way to end the worker thread safely, std::terminate() is the same as this
        throw std::runtime_error("Received hard shutdown command from farmer.");
    default: ;
    }

    // 2) Handle depending on the worker state
    //######################################################
    switch (_myState)
    {
    case WorkerState::IDLE:
        // Handling messages if the worker is idle (no work thread)

        switch (type)
        {
        case MsgType::FARMER_DATA:
            {
                const auto data = msgpack23::unpack<FarmerData>(binary);
                _workerHandlers.saveData(data);

                if (_workerHandlers.hasBinaries(data.problemGUID))
                {
                    // Can start doing work now, has all binary files
                    _start_worker_thread(data.solverID);
                }
                else
                {
                    // Needs to first get required binaries from farmer
                    _send(MsgType::BINARIES_REQUEST, BinariesRequest(data.solverID, data.problemGUID));
                }
            }
            break;
        case MsgType::FARMER_BINARIES:
            {
                const auto binaries = msgpack23::unpack<FarmerBinaries>(binary);

                _workerHandlers.saveBinaries(binaries);
                // We got all required binaries, work can now begin
                _start_worker_thread(binaries.solverID);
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
    zmq::message_t results;
    auto r = _threadSocket.recv(results, zmq::recv_flags::none);
    _workerThread.join();

    // Send back WorkerResults
    _send(MsgType::WORKER_RESULTS, std::vector<std::byte>{
              static_cast<std::byte*>(results.data()),
              static_cast<std::byte*>(results.data()) + results.size()
          });

    _myState = WorkerState::IDLE;
    // Ask farmer for more work
    _send(MsgType::WORK_REQUEST);
}


void WorkerClient::client_loop()
{
    _poller.wait(std::chrono::milliseconds{-1});
}
