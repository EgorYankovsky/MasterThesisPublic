#include "MainHeader.h"

#include "Mesh/Builder/TimeBuilder.h"

int main() {
    ConsoleLogger main_logger;
    main_logger.write_default_message("Program started working.");
    
    std::unique_ptr<EquationInfoBuffer> info_buff;
    TimeBuffer time_buff; AreaBuffer area_buff;

    read_buffers(info_buff, time_buff, area_buff);

    main_logger.write_pass_message("All buffers read.");


    CartesianBuilder cb(area_buff, info_buff);
    auto c = cb.generate();

    TimeBuilder tb;
    auto a = tb.generate(time_buff, info_buff);
    

    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}

void read_buffers(EquationInfoBuffer& eib, TimeBuffer& tb, AreaBuffer& ab) {
    //EquationInfoReader info_reader;
//info_reader.read();
//auto info_buff = info_reader.get_buffer();
//TimeReader time_reader;
//time_reader.read();
//auto time_buff = time_reader.get_buffer();
//AreaReader area_reader;
//area_reader.read();
//auto area_buff = area_reader.get_buffer();
}