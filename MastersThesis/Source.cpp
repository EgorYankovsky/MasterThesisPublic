#include "MainHeader.h"
//#include "Solver/Gauss.h"

int main() {
    return 0;
    ConsoleLogger main_logger; main_logger.write_default_message("Program started working.");
    
    clean_writable_directories();
    main_logger.write_pass_message("Writable folders cleaned.");

    DirectTaskInfoBuffer direct_info_buff; TimeBuffer time_buff; AreaBuffer2D entire_field_buff;
    std::vector<AreaBuffer3D> anomalies{}; std::vector<Receiver> receivers{};
    read_buffers(direct_info_buff, time_buff, entire_field_buff, anomalies, receivers);
    main_logger.write_pass_message("All direct task information read.");
    InverseTaskInfoBuffer inverse_info_buff;
    read_buffer(inverse_info_buff); main_logger.write_pass_message("All inverse task information read.");

    std::unique_ptr<DirectTask> direct_task = std::make_unique<DirectTask>(direct_info_buff.get_equation_type(), time_buff.get_time_sceme(),
                                                                           time_buff.get_time_basis(), &receivers, direct_info_buff.get_electric_current_density(),
                                                                           direct_info_buff.get_induction_loop_radius());

    std::unique_ptr<GeometryInverseTask> inverse_task = std::make_unique<GeometryInverseTask>(inverse_info_buff.get_task_type(),
                                                                                              inverse_info_buff.get_physical_parameters(),
                                                                                              inverse_info_buff.get_geometric_parameters());
    inverse_task->set_direct_solver(std::move(direct_task));
    inverse_task->generate_synthetic_data(direct_info_buff, time_buff, entire_field_buff, anomalies, receivers);
    inverse_task->solve(anomalies[0], direct_info_buff);
    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}