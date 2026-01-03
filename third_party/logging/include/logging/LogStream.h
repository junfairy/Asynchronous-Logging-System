#pragma once
#include "FixedBuffer.h"

#include <string>
#include <type_traits>
#include <cstring>
#include <cstdio>

namespace logging {

class LogStream {
public:
    using Buffer = FixedBuffer<4000>;

    /* ---------- string ---------- */

    LogStream& operator<<(const char* str);
    LogStream& operator<<(const std::string& s);

    /* ---------- integer (template, 核心) ---------- */

    template<typename T>
    typename std::enable_if<std::is_integral<T>::value, LogStream&>::type
    operator<<(T v) {
        formatInteger(v);
        return *this;
    }

    /* ---------- others ---------- */

    LogStream& operator<<(double v);
    LogStream& operator<<(char v);

    const Buffer& buffer() const { return buffer_; }

private:
    template<typename T>
    void formatInteger(T v) {
        char buf[32];
        char* p = buf + sizeof(buf);

        using UnsignedT = typename std::make_unsigned<T>::type;
        UnsignedT i;
        bool neg = false;

        if constexpr (std::is_signed<T>::value) {
            if (v < 0) {
                neg = true;
                i = static_cast<UnsignedT>(-v);
            } else {
                i = static_cast<UnsignedT>(v);
            }
        } else {
            i = v;
        }

        do {
            *--p = char('0' + (i % 10));
            i /= 10;
        } while (i);

        if (neg) *--p = '-';

        buffer_.append(p, buf + sizeof(buf) - p);
    }

private:
    Buffer buffer_;
};

} // namespace logging
