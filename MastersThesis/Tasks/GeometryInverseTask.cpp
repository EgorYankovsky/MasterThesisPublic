#include "GeometryInverseTask.h"

void GeometryInverseTask::prepare_default_direct_task_solver() {

}

void GeometryInverseTask::generate_synthetic_data(const DirectTaskInfoBuffer& direct_info, const TimeBuffer& time_info, const AreaBuffer2D& area_info,
                                                  const std::vector<AreaBuffer3D> anomalies_info, const std::vector<Receiver> receivers) {
    std::unique_ptr<FileLogger> fl = std::make_unique<FileLogger>();
    try {
        if (_direct_task_solver_synthetic == nullptr_t())
            throw std::runtime_error("Synthetic direct task solver isn't initialized.");
        _direct_task_solver_synthetic->build_axisymmetric_mesh(area_info, direct_info);
        _direct_task_solver_synthetic->build_time_mesh(time_info, direct_info);
        MKL_INT iparm_axissymmetric[64]; set_pardiso_100000_iparam(iparm_axissymmetric);
        _direct_task_solver_synthetic->calculate_axisymmetric_field(new PardisoSolver(iparm_axissymmetric));
        _direct_task_solver_synthetic->set_axisymmetric_A();
        _direct_task_solver_synthetic->update_instance();
        _direct_task_solver_synthetic->measure_intensity_of_electromagnetic_field();
        _direct_task_solver_synthetic->measure_EMF_of_electromagnetic_field();
        for (size_t i(0); i < anomalies_info.size(); ++i) {
            _direct_task_solver_synthetic->build_anomalous_mesh(anomalies_info[i], direct_info, i);
            MKL_INT iparm_anomalous[64]; set_pardiso_Artyom_iparam(iparm_anomalous);
            _direct_task_solver_synthetic->calculate_anomalous_field(new PardisoSolver(iparm_anomalous), i);
            _direct_task_solver_synthetic->add_anomalous_A(i);
            _direct_task_solver_synthetic->update_instance();
            _direct_task_solver_synthetic->write_last_anomaly_measures();
            _direct_task_solver_synthetic->measure_intensity_of_electromagnetic_field();
            _direct_task_solver_synthetic->measure_EMF_of_electromagnetic_field();
            break;
        }
    }
    catch (std::runtime_error& rt) {
        fl->write_alert_message("Runtime error at InverseTask::generate_synthetic_data: " + std::string(rt.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at InverseTask::generate_synthetic_data: " + std::string(ex.what()));
    }
}

void GeometryInverseTask::prepare_direct_data(AreaBuffer3D& anomaly) {
    anomaly._areas[0].sigma = _physical_parameters[0];
    double_t anom_middle_x = 0.5 * (anomaly._nodes_x[1] + anomaly._nodes_x[2]);
    double_t anom_middle_y = 0.5 * (anomaly._nodes_y[1] + anomaly._nodes_y[2]);
    double_t anom_middle_z = 0.5 * (anomaly._nodes_z[3] + anomaly._nodes_z[4]);
    anomaly._nodes_x[1] = anom_middle_x - _geometric_parameters[0];
    anomaly._nodes_x[2] = anom_middle_x + _geometric_parameters[3];
    anomaly._nodes_y[1] = anom_middle_y - _geometric_parameters[1];
    anomaly._nodes_y[2] = anom_middle_y + _geometric_parameters[4];
    anomaly._nodes_z[3] = anom_middle_z - _geometric_parameters[2];
    anomaly._nodes_z[4] = anom_middle_z + _geometric_parameters[5];
}

void 
GeometryInverseTask::solve(AreaBuffer3D& anomaly, const DirectTaskInfoBuffer& dtib, const double_t accuracy) {
    // Count functional.
    double_t eps(0.0);

    auto equation_type = _direct_task_solver_synthetic->_equation_type;
    auto time_scheme = _direct_task_solver_synthetic->_time_scheme;
    auto time_basis = _direct_task_solver_synthetic->_time_basis;
    auto receivers = _direct_task_solver_synthetic->_receivers;
    auto electric = _direct_task_solver_synthetic->electric_current_density;
    auto induction_loop_radius = _direct_task_solver_synthetic->induction_loop_radius;

    auto& elements = _direct_task_solver_synthetic->_mesh3D[0].get_local_elements_ref(); // Dirty moment.

    // Process of solution.
    while (accuracy <= eps) {
        _direct_task_solver_current = std::make_unique<DirectTask>(equation_type, time_scheme,
                                                                   time_basis, receivers, electric,
                                                                   induction_loop_radius);
        // Copy 2D solution.
        _direct_task_solver_current->_mesh2D = _direct_task_solver_synthetic->_mesh2D;
        _direct_task_solver_current->_A_2D = _direct_task_solver_synthetic->_A_2D;
        _direct_task_solver_current->_E_2D = _direct_task_solver_synthetic->_E_2D;

        // Copy time mesh.
        _direct_task_solver_current->_time_mesh = _direct_task_solver_synthetic->_time_mesh;
        prepare_direct_data(anomaly);

        // Mesh building.
        _direct_task_solver_current->build_anomalous_mesh(anomaly, dtib, 0);
        
        // Direct task solving prep.
        MKL_INT iparm_anomalous[64]; set_pardiso_Artyom_iparam(iparm_anomalous);
        _direct_task_solver_current->calculate_anomalous_field(new PardisoSolver(iparm_anomalous), 0);
        _direct_task_solver_current->add_anomalous_A(0);
        _direct_task_solver_current->update_instance();



    }
}

void GeometryInverseTask::generate_SLAE(const std::vector<Receiver>& receivers, const Vector& deltB) {
    matrix = new Matrix(deltB.get_size()); matrix->fill(_direct_task_solver_synthetic, _direct_task_solver_current, deltB);
    vector = new Vector(deltB.get_size()); vector->fill(_direct_task_solver_synthetic, _direct_task_solver_first, 
                                                        _direct_task_solver_current, deltB);
    /*solver->solve(matrix, vector);*/

}
