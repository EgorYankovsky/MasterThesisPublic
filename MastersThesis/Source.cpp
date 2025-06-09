#include "MainHeader.h"

//#include "Mesh/Builder/TimeBuilder.h"

static void read_buffers(EquationInfoBuffer& eib, TimeBuffer& tb, AreaBuffer3D& ab, std::vector<AreaBuffer3D>& anb, std::vector<Receiver>& receivers) {
    EquationInfoReader info_reader; info_reader.read();
    eib = info_reader.get_buffer();
    TimeReader time_reader; time_reader.read();
    tb = time_reader.get_buffer();
    AreaReader3D entire_field_reader; entire_field_reader.read_entire_field();
    ab = entire_field_reader.get_entire_field_buffer();
    AreaReader3D anomaly_field_reader; anomaly_field_reader.read_anomalies();
    anb = anomaly_field_reader.get_anomalies_buffers();
    ReceiversReader receivers_reader; receivers_reader.read();
    receivers = receivers_reader.get_buffer();
}

int main() {
    ConsoleLogger main_logger;
    main_logger.write_default_message("Program started working.");

    if (FolderManager::is_2D_mesh_exists() and FolderManager::is_2D_solution_exists()) {
        main_logger.write_default_message("Detected mesh and solution for 2D problem. Shall I delete them? [y/n]");
        std::string user_ans;
        std::cin >> user_ans;
        if (user_ans == "y") {
            FolderManager::clear_interim_folder();
            FolderManager::clear_output_folder();
        }
        else {
            // read that.
        }
    }
    else {
        FolderManager::clear_interim_folder();
        FolderManager::clear_output_folder();
    }

    main_logger.write_pass_message("Writable folders cleaned.");

    EquationInfoBuffer info_buff;
    TimeBuffer time_buff; AreaBuffer3D entire_field_buff;
    std::vector<AreaBuffer3D> anomalies{};
    std::vector<Receiver> receivers{};
    read_buffers(info_buff, time_buff, 
                 entire_field_buff, anomalies, receivers); 
    main_logger.write_pass_message("All buffers read.");

    DirectTask direct_task(info_buff.get_equation_type(), time_buff.get_time_sceme(), time_buff.get_time_basis(), &receivers,
                           info_buff.get_electric_current_density(), info_buff.get_induction_loop_radius());
    direct_task.build_axisymmetric_mesh(entire_field_buff, info_buff); main_logger.write_pass_message("2D mesh built.");
    direct_task.build_time_mesh(time_buff, info_buff); main_logger.write_pass_message("Time mesh built.");
    main_logger.write_default_message("2D task solving started.");
    direct_task.calculate_axisymmetric_field(new PardisoSolver());
    main_logger.write_pass_message("2D task solved.");
    
    direct_task.measure_intensity_of_electromagnetic_field(); // ! Parallel (E)
    direct_task.measure_EMF_of_electromagnetic_field(); // ! Parallel (ÝÄÑ)
    
    return 0;
    for (const auto& anomaly : anomalies) {
        //CartesianBuilder mesh_builder_3D(anomaly, info_buff); auto mesh_3D = mesh_builder_3D.generate();
        //main_logger.write_pass_message("3D mesh built."); MeshWriter::write_3D_mesh(&mesh_3D, 1);
        //FEM3D fem3D(&mesh_3D, &time_mesh, info_buff.get_equation_type(), time_buff.get_time_sceme(), time_buff.get_time_basis());
        //fem3D.set_solver(new LOS());
        //fem3D.solve();
        //fem3D.write_test_output_at_every_time(1.0, 1.0, 1.0);
        //fem3D.write_answer();
        break;
    }

    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}