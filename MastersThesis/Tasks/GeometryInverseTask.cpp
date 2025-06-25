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