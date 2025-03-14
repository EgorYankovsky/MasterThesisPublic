#include "MainHeader.h"

int main() {
    std::unique_ptr<ILogger> main_logger = std::make_unique<ConsoleLogger>();
    main_logger->write_default_message(std::make_unique<DefaultMessage>("Program started working."));

    EquationInfoReader eq_reader;
    eq_reader.read();
    auto buf = eq_reader.get_buffer();

    main_logger->write_default_message(std::make_unique<DefaultMessage>("Program finished working."));
    return 0;
}