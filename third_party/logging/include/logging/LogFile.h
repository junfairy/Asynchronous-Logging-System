#pragma once
#include <cstdio>
#include <string>

namespace logging {
class LogFile {
public:
    explicit LogFile(const std::string& filename)
        : fp_(fopen(filename.c_str(), "ae")) {
        setvbuf(fp_, buffer_, _IOFBF, sizeof(buffer_));
    }

    ~LogFile() {
        fclose(fp_);
    }

    void append(const char* data, size_t len) {
        fwrite(data, 1, len, fp_);
    }

    void flush() {
        fflush(fp_);
    }

private:
    FILE* fp_;
    char buffer_[64 * 1024];
};
} // namespace logging
