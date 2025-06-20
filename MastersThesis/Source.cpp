#include "MainHeader.h"

int main() {
    ConsoleLogger main_logger; main_logger.write_default_message("Program started working.");
    
    clean_writable_directories();
    main_logger.write_pass_message("Writable folders cleaned.");

    DirectTaskInfoBuffer direct_info_buff; TimeBuffer time_buff; AreaBuffer2D entire_field_buff;
    std::vector<AreaBuffer3D> anomalies{}; std::vector<Receiver> receivers{};
    read_buffers(direct_info_buff, time_buff, entire_field_buff, anomalies, receivers);
    main_logger.write_pass_message("All direct task information read.");
    InverseTaskInfoBuffer inverse_info_buff;
    read_buffer(inverse_info_buff);
    main_logger.write_pass_message("All inverse task information read.");

    std::unique_ptr<DirectTask> direct_task = std::make_unique<DirectTask>(direct_info_buff.get_equation_type(), time_buff.get_time_sceme(),
                                                                           time_buff.get_time_basis(), &receivers, direct_info_buff.get_electric_current_density(),
                                                                           direct_info_buff.get_induction_loop_radius());

    std::unique_ptr<InverseTask> inverse_task = std::make_unique<InverseTask>(inverse_info_buff.get_task_type());
    inverse_task->set_direct_solver(std::move(direct_task));
    inverse_task->generate_synthetic_data(direct_info_buff, time_buff, entire_field_buff, anomalies, receivers);

    
    // Solving cylindrical problem.
    //direct_task.build_axisymmetric_mesh(entire_field_buff, info_buff); main_logger.write_pass_message("2D mesh built.");
    //direct_task.build_time_mesh(time_buff, info_buff); main_logger.write_pass_message("Time mesh built.");
    //main_logger.write_default_message("2D task solving started.");
    //MKL_INT iparm_axissymmetric[64];
    //set_pardiso_100000_iparam(iparm_axissymmetric);
    //direct_task.calculate_axisymmetric_field(new PardisoSolver(iparm_axissymmetric));
    //main_logger.write_pass_message("2D task solved.");
    //direct_task.measure_intensity_of_electromagnetic_field(); // ! Parallel (E)
    //direct_task.measure_EMF_of_electromagnetic_field(); // ! Parallel ()
    ////return 0;
    for (size_t i(0); i < anomalies.size(); ++i) {
        //direct_task.build_anomalous_mesh(anomalies[i], info_buff, i);
        //main_logger.write_default_message("3D task " + std::to_string(i) + " solving started.");
        //MKL_INT iparm_anomalous[64]; set_pardiso_Artyom_iparam(iparm_anomalous);
        //direct_task.calculate_anomalous_field(new PardisoSolver(iparm_anomalous), i);
        //main_logger.write_pass_message("3D task " + std::to_string(i) + " solved.");
        //direct_task.measure_intensity_of_electromagnetic_field(); // ! Parallel (E)
        ////direct_task.measure_EMF_of_electromagnetic_field(); // ! Parallel ()
        //break;
    }

    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}