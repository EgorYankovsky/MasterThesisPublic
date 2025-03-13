#include "MainHeader.h"

#include "Logger/FileLogger.h"

int main() {
    std::unique_ptr<ILogger> main_logger = std::make_unique<FileLogger>();

    return 0;
}