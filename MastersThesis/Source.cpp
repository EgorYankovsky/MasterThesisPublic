#include "MainHeader.h"

#include "Mesh/Builder/TimeBuilder.h"

int main() {
    std::unique_ptr<ILogger> main_logger = std::make_unique<ConsoleLogger>();
    main_logger->write_default_message(std::make_unique<DefaultMessage>("Program started working."));
    std::unique_ptr<EquationInfoReader> info_reader = std::make_unique<EquationInfoReader>();
    info_reader->read();
    auto info_buff = info_reader->get_buffer();
    std::unique_ptr<TimeReader> time_reader = std::make_unique<TimeReader>();
    time_reader->read();
    auto time_buff = time_reader->get_buffer();
    std::unique_ptr<AreaReader> area_reader = std::make_unique<AreaReader>();
    area_reader->read();
    auto area_buff = area_reader->get_buffer();
    main_logger->write_pass_message(std::make_unique<PassMessage>("All buffers read."));


    CartesianBuilder cb(area_buff, info_buff);
    auto c = cb.generate();

    TimeBuilder tb;
    auto a = tb.generate(time_buff, info_buff);
    

    main_logger->write_pass_message(std::make_unique<PassMessage>("Program finished working successfully."));
    return 0;
}