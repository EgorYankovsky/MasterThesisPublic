#pragma once

#include <filesystem>
#include <sstream>
#include <regex>
#include <fstream>

#include <LoggersHeader.h>
//#include "..\..\Logger\FileLogger.h"

#include "..\..\ParametersHeader.h"

class ReceiversReader {
private:
    const static std::string default_path;
    std::vector<Receiver> _receivers;
    Receiver set_receiver(const std::string content);

public:
    void read(const std::string& file_path);
    inline void read() { read(default_path); }
    inline std::vector<Receiver> get_buffer() const { return _receivers; }
    ~ReceiversReader() {}
};
