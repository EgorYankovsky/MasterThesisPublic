#include "MainHeader.h"

#include "Mesh/Builder/TimeBuilder.h"


static void read_buffers(EquationInfoBuffer& eib, TimeBuffer& tb, AreaBuffer2D& ab, std::vector<AreaBuffer3D>& anb) {
    EquationInfoReader info_reader; info_reader.read();
    eib = info_reader.get_buffer();
    TimeReader time_reader; time_reader.read();
    tb = time_reader.get_buffer();
    AreaReader2D entire_field_reader; entire_field_reader.read();
    ab = entire_field_reader.get_buffer();
    //AreaReader3D anomalies_fields; anomalies_fields.read();
    //anb = anomalies_fields.get_buffer();
}

int main() {
    ConsoleLogger main_logger;
    main_logger.write_default_message("Program started working.");

    EquationInfoBuffer info_buff;
    TimeBuffer time_buff; AreaBuffer2D entire_field_buff;
    std::vector<AreaBuffer3D> anomalies{};
    read_buffers(info_buff, time_buff, entire_field_buff, anomalies);
    
    main_logger.write_pass_message("All buffers read.");
    
    //CartesianBuilder cb(area_buff, info_buff); auto c = cb.generate();
    //TimeBuilder tb; auto a = tb.generate(time_buff, info_buff);
    


    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}