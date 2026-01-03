#include "logging/LogStream.h"

namespace logging {

LogStream& LogStream::operator<<(const char* str) {
    if (str) {
        buffer_.append(str, std::strlen(str));
    } else {
        buffer_.append("(null)", 6);
    }
    return *this;
}

LogStream& LogStream::operator<<(const std::string& s) {
    buffer_.append(s.data(), s.size());
    return *this;
}

LogStream& LogStream::operator<<(double v) {
    char buf[32];
    int len = std::snprintf(buf, sizeof(buf), "%.12g", v);
    buffer_.append(buf, len);
    return *this;
}

LogStream& LogStream::operator<<(char v) {
    buffer_.append(&v, 1);
    return *this;
}

} // namespace logging
