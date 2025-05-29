#include "MainHeader.h"

#include "Mesh/Builder/TimeBuilder.h"

static void read_buffers(EquationInfoBuffer& eib, TimeBuffer& tb, AreaBuffer2D& ab, std::vector<AreaBuffer3D>& anb) {
    EquationInfoReader info_reader; info_reader.read();
    eib = info_reader.get_buffer();
    TimeReader time_reader; time_reader.read();
    tb = time_reader.get_buffer();
    AreaReader2D entire_field_reader; entire_field_reader.read();
    ab = entire_field_reader.get_buffer();
    AreaReader3D anomaly_field; anomaly_field.read();
    anb = anomaly_field.get_buffers();
}

int main() {
    ConsoleLogger main_logger;
    main_logger.write_default_message("Program started working.");

    FolderManager::clear_interim_folder();
    FolderManager::clear_output_folder();
    main_logger.write_pass_message("Writable folders cleaned.");

    EquationInfoBuffer info_buff;
    TimeBuffer time_buff; AreaBuffer2D entire_field_buff;
    std::vector<AreaBuffer3D> anomalies{};
    read_buffers(info_buff, time_buff, entire_field_buff, anomalies);
    
    main_logger.write_pass_message("All buffers read.");
    
    CylindricalBuilder mesh_builder_2D(entire_field_buff, info_buff); auto mesh_2D = mesh_builder_2D.generate();
    main_logger.write_pass_message("2D mesh built."); MeshWriter::write_2D_mesh(&mesh_2D);
    
    TimeBuilder time_builder; auto time_mesh = time_builder.generate(time_buff, info_buff);
    main_logger.write_pass_message("Time mesh built."); MeshWriter::write_time_mesh(&time_mesh);
    
    
    main_logger.write_default_message("2D task solving started.");
    //FEM2D fem2D(&mesh_2D, info_buff.get_equation_type());
    FEM2D fem2D(&mesh_2D, &time_mesh, info_buff.get_equation_type(), time_buff.get_time_sceme(), time_buff.get_time_basis());
    fem2D.set_solver(new MCG());
    fem2D.solve();
    fem2D.write_test_output_at_every_time(2.5, 2.5);
    //fem2D.write_answer();
    main_logger.write_pass_message("2D task solved.");
    
    return 0;
    for (const auto& anomaly : anomalies) {
        CartesianBuilder mesh_builder_3D(anomaly, info_buff); auto mesh_3D = mesh_builder_3D.generate();
        main_logger.write_pass_message("3D mesh built."); MeshWriter::write_3D_mesh(&mesh_3D, 1);
        FEM3D fem3D(&mesh_3D, &time_mesh, info_buff.get_equation_type(), time_buff.get_time_sceme(), time_buff.get_time_basis());
        fem3D.set_solver(new LOS());
        fem3D.solve();
        fem3D.write_test_output_at_every_time(1.0, 1.0, 1.0);
        //fem3D.write_answer();
        break;
    }

    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}