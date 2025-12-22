#include "WorkerServer.h"

std::string WorkerServer::_generate_worker_id()
{
    auto t = std::chrono::steady_clock::now().time_since_epoch();
    int64_t ts = std::chrono::duration_cast<std::chrono::microseconds>(t).count();
    static std::mt19937_64 rng(std::random_device{}());
    return "worker_" + std::to_string(ts << 10 | std::uniform_int_distribution(0, 1023)(rng));
}
