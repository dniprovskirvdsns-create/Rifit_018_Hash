#include "rift_time.hpp"
#include <chrono>
#include <cstdio>

namespace rift::time {

uint64_t steady_ms() {
    using namespace std::chrono;
    auto now = steady_clock::now().time_since_epoch();
    return static_cast<uint64_t>(duration_cast<milliseconds>(now).count());
}

std::string format_ms(uint64_t ms) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%llu ms", static_cast<unsigned long long>(ms));
    return std::string(buf);
}

} // namespace rift::time
