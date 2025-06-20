#include "DirectTask.h"

#include <math.h>

double_t DirectTask::electric_current_density = 0.0;
double_t DirectTask::induction_loop_radius = 0.0;

FEM2D* DirectTask::fem2d_instance = nullptr_t();
std::vector<FEM3D>* DirectTask::fems3d_instances = nullptr_t();

[[maybe_unused]]
std::variant<double_t, vector3D> DirectTask::get_A_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector) {
    double_t r = sqrt(x * x + y * y);
    auto value = FEM2D::instance->get_A_at(r, z, t);
    double_t Ax = -value * y / r;
    double_t Ay =  value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) return value;
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
        auto vector_i = fem3D->get_A_at(x, y, z, t);
        Ax += vector_i[0];
        Ay += vector_i[1];
        return vector3D{ Ax, Ay, 0.0 };
    }
}

[[maybe_unused]]
std::variant<double_t, vector3D> DirectTask::get_E_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_E_at(r, z, t);
    double_t Ex = -value * y / r; double_t Ey =  value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) {
        if (return_as_vector) return vector3D{ Ex, Ey, 0.0 };
        else return value;
    }
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
        auto vector_i = fem3D->get_E_at(x, y, z, t);
        Ex += vector_i[0];
        Ey += vector_i[1];
        return vector3D{ Ex, Ey, 0.0 };
    }
}

vector3D DirectTask::get_A_at_vec(double_t x, double_t y, double_t z, double_t t) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_A_at(r, z, t);
    double_t Ax = -value * y / r; double_t Ay = value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (fems3D_ptr and fems3D_ptr->size() != 0)
        for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
            auto vector_i = fem3D->get_A_at(x, y, z, t);
            Ax += vector_i[0];
            Ay += vector_i[1];
        }
    return vector3D{ Ax, Ay, 0.0 };
}

vector3D DirectTask::get_E_at_vec(double_t x, double_t y, double_t z, double_t t) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_E_at(r, z, t);
    double_t Ex = -value * y / r; double_t Ey = value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) return vector3D{ Ex, Ey, 0.0 };
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
            auto vector_i = fem3D->get_E_at(x, y, z, t);
            Ex += vector_i[0];
            Ey += vector_i[1];
        }
    return vector3D{ Ex, Ey, 0.0 };
}

vector3D DirectTask::get_E_at_vec(double_t x, double_t y, double_t z, size_t index_t) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_E_at(r, z, index_t);
    double_t Ex = -value * y / r; double_t Ey = value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) return vector3D{ Ex, Ey, 0.0 };
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
        auto vector_i = fem3D->get_E_at(x, y, z, index_t); // ACHTUNG!!!!
        Ex += vector_i[0];
        Ey += vector_i[1];
    }
    return vector3D{ Ex, Ey, 0.0 };
}

std::pair<double_t, bool> DirectTask::select_previous_sigma_at(double_t x, double_t y, double_t z) {
    const double_t r = sqrt(x * x + y * y);
    const double_t current_sigma = fem2d_instance->get_sigma_at(r, z);
    
    if (!fems3d_instances || fems3d_instances->empty()) return {current_sigma, false};
    
    for (auto& fem3d : *fems3d_instances) {
        if (fem3d.get_sigma_at(x, y, z) != current_sigma) {
            return {current_sigma, true};
        }
    }
    
    return {current_sigma, false};
}

void DirectTask::build_axisymmetric_mesh(const AreaBuffer2D& area_buffer, const DirectTaskInfoBuffer& info_buffer) {
    CylindricalBuilder mesh_builder_2D(area_buffer, info_buffer);
    _mesh2D = mesh_builder_2D.generate();
    MeshWriter::write_2D_mesh(&_mesh2D);
}

void DirectTask::build_anomalous_mesh(const AreaBuffer3D& anomaly, const DirectTaskInfoBuffer& info_buff, size_t anomaly_num) {
    CartesianBuilder mesh_builder_3D(anomaly, info_buff); auto mesh_3D = mesh_builder_3D.generate();
    _mesh3D.push_back(mesh_3D);
    //MeshWriter::write_3D_mesh(&mesh_3D, anomaly_num);
}

void DirectTask::build_time_mesh(const TimeBuffer& time_buff, const DirectTaskInfoBuffer& info_buffer) {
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
        _fem2D->calculate_intensity_of_electromagnetic_field(_time_basis);
        _fem2D->write_answer(); // ! Parallel
        DirectTask::fem2d_instance = _fem2D;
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

void DirectTask::calculate_anomalous_field(ISolver* solver, size_t task_number) {
    FileLogger* fl = new FileLogger();
    try {
        if (!_fem3D) _fem3D = new std::vector <FEM3D>();
        fl->write_default_message("DirectTask: calculating anomaly field begun.");
        FEM3D* fem3D = new FEM3D(&_mesh3D[task_number], &_time_mesh, _equation_type, _time_scheme, _time_basis);
        fem3D->set_solver(solver);
        fem3D->solve();
        fem3D->calculate_intensity_of_electromagnetic_field(_time_basis);
        fem3D->write_answer();
        fem3D->measure_intensity_of_anomalious_field(*_receivers, &_time_mesh);
        _fem3D->push_back(*fem3D);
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

void DirectTask::measure_intensity_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto& receiver_i = _receivers->at(i);
                auto value = get_E_at_vec(receiver_i.x, receiver_i.y, receiver_i.z, time_sec);
                auto scalar = sqrt(value[0] * value[0] + value[1] * value[1]);
                values.push_back(scalar);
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