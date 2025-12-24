#pragma once

enum class MsgType
{
    WORK_REQUEST,
    BINARIES_REQUEST,
    FARMER_DATA,
    FARMER_BINARIES,
    WORKER_RESULTS,
    WORKER_STATUS_REQUEST,
    WORKER_STATUS_RESPONSE,
    HARD_SHUTDOWN,
};

// TODO: Temporary, for debugging only
inline const char* msg_type_to_string(const MsgType type)
{
    switch (type)
    {
    case MsgType::WORK_REQUEST: return "WORK_REQUEST";
    case MsgType::BINARIES_REQUEST: return "BINARIES_REQUEST";
    case MsgType::FARMER_DATA: return "FARMER_DATA";
    case MsgType::FARMER_BINARIES: return "FARMER_BINARIES";
    case MsgType::WORKER_RESULTS: return "WORKER_RESULTS";
    case MsgType::WORKER_STATUS_REQUEST: return "WORKER_STATUS_REQUEST";
    case MsgType::WORKER_STATUS_RESPONSE: return "WORKER_STATUS_RESPONSE";
    case MsgType::HARD_SHUTDOWN: return "HARD_SHUTDOWN";
    default: return "UNKNOWN";
    }
}
