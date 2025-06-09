#include "DirectTask.h"

#include <math.h>

double_t DirectTask::electric_current_density = 0.0;
double_t DirectTask::induction_loop_radius = 0.0;

void DirectTask::build_axisymmetric_mesh(AreaBuffer2D& area_buffer, EquationInfoBuffer& info_buffer) {
    CylindricalBuilder mesh_builder_2D(area_buffer, info_buffer);
    _mesh2D = mesh_builder_2D.generate();
    MeshWriter::write_2D_mesh(&_mesh2D);
}

void DirectTask::build_axisymmetric_mesh(AreaBuffer3D& area_buffer, EquationInfoBuffer& info_buffer) {
    auto a = area_buffer.get_converted_to_2D();
    CylindricalBuilder mesh_builder_2D(a, info_buffer);
    _mesh2D = mesh_builder_2D.generate();
    MeshWriter::write_2D_mesh(&_mesh2D);
}

void DirectTask::build_anomalous_mesh(std::vector<AreaBuffer3D>& anomalies, EquationInfoBuffer& info_buffer) {
}

void DirectTask::build_time_mesh(TimeBuffer& time_buff, EquationInfoBuffer& info_buffer) {
    TimeBuilder time_builder; 
    _time_mesh = time_builder.generate(time_buff, info_buffer);
    MeshWriter::write_time_mesh(&_time_mesh);
}

void DirectTask::calculate_axisymmetric_field(ISolver* solver) {
    FileLogger* fl = new FileLogger();
    try {
        fl->write_default_message("DirectTask: calculating axisymmetric field begun.");
        _fem2D = new FEM2D(&_mesh2D, &_time_mesh, _equation_type, _time_scheme, _time_basis);
        _fem2D->set_solver(solver);
        _fem2D->solve(induction_loop_radius, electric_current_density);
        _fem2D->calculate_intensity_of_electromagnetic_field();
        _fem2D->write_answer(); // ! Parallel
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::calculate_axisymmetric_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::calculate_axisymmetric_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Axisymmetric field calculated");
    delete fl;
}

void DirectTask::calculate_anomalous_fields(ISolver* solver) {

}

void DirectTask::measure_intensity_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto r_i = sqrt(_receivers->at(i).x * _receivers->at(i).x + _receivers->at(i).y * _receivers->at(i).y);
                auto z_i = _receivers->at(i).z;
                values.push_back(_fem2D->get_E_at(r_i, z_i, time_sec));
            }
            _indications_of_intensity_of_electromagnetic_field.push_back(values);
        }
        MeasureWriter::write_E(&_indications_of_intensity_of_electromagnetic_field);
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::measure_electromagnetic_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::measure_electromagnetic_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Electromagnetic field measured.");
    delete fl;
}

void DirectTask::measure_EMF_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto r_i = sqrt(_receivers->at(i).x * _receivers->at(i).x + _receivers->at(i).y * _receivers->at(i).y);
                auto z_i = _receivers->at(i).z;
                values.push_back(_fem2D->get_E_at(r_i, z_i, time_sec));
            }
            for (size_t i(1); i < values.size(); ++i) values[i] *= 2.0 * _pi * induction_loop_radius;
            _indications_of_EMF_of_electromagnetic_field.push_back(values);
        }
        MeasureWriter::write_EMF(&_indications_of_EMF_of_electromagnetic_field);
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::measure_electromagnetic_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::measure_electromagnetic_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Electromagnetic field measured.");
    delete fl;
}
