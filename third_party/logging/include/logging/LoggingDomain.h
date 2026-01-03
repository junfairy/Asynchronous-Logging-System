#pragma once

#include <cstdint>

namespace logging {

enum class LogDomain : uint8_t {
    /* ---- Core / Infra ---- */
    Core = 0,
    Config,
    Runtime,
    Signal,

    /* ---- Network ---- */
    Net,
    Rpc,
    Http,
    Grpc,

    /* ---- Storage ---- */
    Storage,
    Disk,
    DB,
    Cache,

    /* ---- Security ---- */
    Auth,
    ACL,
    Crypto,

    /* ---- Execution ---- */
    Scheduler,
    Worker,
    Queue,

    /* ---- Observability ---- */
    Metrics,
    Tracing,
    Audit,

    /* ---- Integration ---- */
    External,
    ThirdParty,

    /* ---- Extension ---- */
    User,
    Debug,

    Count  // 用于计数kai的domain数量
};

} // namespace logging
