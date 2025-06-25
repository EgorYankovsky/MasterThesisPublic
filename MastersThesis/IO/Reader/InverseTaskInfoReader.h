#pragma once

#include "..\InputBuffer\InverseTaskInfoBuffer.h"
#include "..\..\Logger\FileLogger.h"
#include <filesystem>
#include <sstream>
#include <regex>
#include <fstream>

namespace fs = std::filesystem;

class InverseTaskInfoReader {
    friend InverseTaskInfoReader;
private:
    const static std::string default_path;
    InverseTaskInfoBuffer buffer;
    void set_parameters(std::vector<double_t>& params, const std::string& info);
public:
    void read(const std::string& file_path);
    inline void read() { read(default_path); }
    inline InverseTaskInfoBuffer get_buffer() const { return buffer; }
    ~InverseTaskInfoReader() {}
};