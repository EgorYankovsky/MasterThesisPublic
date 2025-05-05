#include "MainHeader.h"

#include "Mesh/Builder/TimeBuilder.h"


static void read_buffers(EquationInfoBuffer& eib, TimeBuffer& tb, AreaBuffer& ab) {
    EquationInfoReader info_reader; info_reader.read();
    eib = info_reader.get_buffer();
    TimeReader time_reader; time_reader.read();
    tb = time_reader.get_buffer();
    AreaReader area_reader; area_reader.read();
    ab = area_reader.get_buffer();
}

int main() {
    ConsoleLogger main_logger;
    main_logger.write_default_message("Program started working.");
    
    EquationInfoBuffer info_buff;
    TimeBuffer time_buff; AreaBuffer area_buff;
    read_buffers(info_buff, time_buff, area_buff);
    
    main_logger.write_pass_message("All buffers read.");
    
    CartesianBuilder cb(area_buff, info_buff); auto c = cb.generate();
    TimeBuilder tb; auto a = tb.generate(time_buff, info_buff);
    


    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}