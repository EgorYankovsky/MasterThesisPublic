#include "DirectTask.h"

#include <math.h>

double_t DirectTask::electric_current_density = 0.0;
double_t DirectTask::induction_loop_radius = 0.0;

DirectTask* DirectTask::self_instance = nullptr_t();

//FEM2D* DirectTask::fem2d_instance = nullptr_t();
//std::vector<FEM3D>* DirectTask::fems3d_instances = nullptr_t();

void 
DirectTask::calculate_intensity_of_electromagnetic(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E) {
    switch (_time_basis) {
    case 1: calculate_intensity_of_electromagnetic_1(A, E); break;
    case 2: calculate_intensity_of_electromagnetic_2(A, E); break;
    case 3: calculate_intensity_of_electromagnetic_3(A, E); break;
    default: throw std::runtime_error("Unexpected basis: " + std::to_string(_time_basis));
    }
}

void 
DirectTask::calculate_intensity_of_electromagnetic_1(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E) {
    auto& _time = _time_mesh.get_time_nodes_ref();
    GlobalVector zeros(A[0].get_size());
    E.push_back(zeros);
    for (size_t i(1); i < _time.size(); ++i) {
        double_t delt_t(_time[i] - _time[i - 1]);
        E.push_back(1.0 / delt_t * (A[i - 1] - A[i]));
    }
}

void 
DirectTask::calculate_intensity_of_electromagnetic_2(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E) {
    auto& _time = _time_mesh.get_time_nodes_ref();
    GlobalVector zeros(A[0].get_size());
    E.push_back(zeros);
    E.push_back(zeros);
    for (size_t i(2); i < _time.size(); ++i) {
        double_t delt_t(_time[i] - _time[i - 2]);
        double_t delt_t0(_time[i] - _time[i - 1]);
        double_t delt_t1(_time[i - 1] - _time[i - 2]);
        double_t k((delt_t0 + delt_t) / (delt_t0 * delt_t));
        double_t k1(-1.0 * delt_t / (delt_t0 * delt_t1));
        double_t k2(delt_t0 / (delt_t1 * delt_t));
        E.push_back(-1.0 * (k2 * A[i - 2] + k1 * A[i - 1] + k * A[i]));
    }
}

void 
DirectTask::calculate_intensity_of_electromagnetic_3(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E) {
    auto& _time = _time_mesh.get_time_nodes_ref();
    GlobalVector zeros(A[0].get_size());
    E.push_back(zeros);
    E.push_back(zeros);
    E.push_back(zeros);
    for (size_t i(3); i < _time.size(); ++i) {
        double_t delt_t01 = _time[i] - _time[i - 1];
        double_t delt_t02 = _time[i] - _time[i - 2];
        double_t delt_t03 = _time[i] - _time[i - 3];
        double_t delt_t12 = _time[i - 1] - _time[i - 2];
        double_t delt_t13 = _time[i - 1] - _time[i - 3];
        double_t delt_t23 = _time[i - 2] - _time[i - 3];
        double_t k(1.0 / delt_t01 + 1.0 / delt_t02 + 1.0 / delt_t03);
        double_t k1(-1.0 * (delt_t03 * delt_t02) / (delt_t13 * delt_t12 * delt_t01));
        double_t k2((delt_t03 * delt_t01) / (delt_t23 * delt_t12 * delt_t02));
        double_t k3(-1.0 * (delt_t02 * delt_t01) / (delt_t23 * delt_t13 * delt_t03));
        E.push_back(-1.0 * (k3 * A[i - 3] + k2 * A[i - 2] + k1 * A[i - 1] + k * A[i]));
    }
}

vector3D
DirectTask::get_A_at_axisymmetric(double_t x, double_t y, double_t z, double_t t) {
    FileLogger* fl = new FileLogger();
    vector3D ans = { 0.0, 0.0, 0.0 };
    double_t r = sqrt(x * x + y * y);
    auto& elements_r = _mesh2D.get_local_elements_ref();
    auto& arr_r_r = _mesh2D.get_r_coordinates_ref();
    auto& arr_z_r = _mesh2D.get_z_coordinates_ref();
    auto& time_r = _time_mesh.get_time_nodes_ref();
    try {
        if (r == 0.0 or r <= arr_r_r.front() or arr_r_r.back() <= r or
            z <= arr_z_r.front() or arr_z_r.back() <= z) return ans;

        size_t time_index(0);
        if (time_r.size() > 1 and (t < time_r.front() or time_r.back() < t)) throw new std::runtime_error("Point out of time area.");                                                //
        else while (t != time_r[time_index]) ++time_index;

        auto indexes_r = get_indexes(arr_r_r, r);
        auto indexes_z = get_indexes(arr_z_r, z);
        auto nr = arr_r_r.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = arr_r_r[indexes_r.first]; double_t r1 = arr_r_r[indexes_r.second];
        double_t z0 = arr_z_r[indexes_z.first]; double_t z1 = arr_z_r[indexes_z.second];

        double_t eps = (r - r0) / (r1 - r0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements_r[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_A_2D[time_index](element_rib));
        auto ans2D = BasisFunction::count_2D(q, eps, khi);
        ans[0] = -ans2D * y / r; ans[1] = ans2D * x / r;
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    delete fl;
    return ans;
}

vector3D 
DirectTask::get_E_at_axisymmetric(double_t x, double_t y, double_t z, double_t t) {
    if (_E_2D.size() == 0) calculate_intensity_of_electromagnetic(_A_2D, _E_2D);
    FileLogger* fl = new FileLogger();
    vector3D ans = { 0.0, 0.0, 0.0 };
    double_t r = sqrt(x * x + y * y);
    auto& elements_r = _mesh2D.get_local_elements_ref();
    auto& arr_r_r = _mesh2D.get_r_coordinates_ref();
    auto& arr_z_r = _mesh2D.get_z_coordinates_ref();
    auto& time_r = _time_mesh.get_time_nodes_ref();
    try {
        if (r == 0.0 or r <= arr_r_r.front() or arr_r_r.back() <= r or
                        z <= arr_z_r.front() or arr_z_r.back() <= z) return ans;

        size_t time_index(0);
        if (time_r.size() > 1 and (t < time_r.front() or time_r.back() < t)) throw new std::runtime_error("Point out of time area.");                                                //
        else while (t != time_r[time_index]) ++time_index;

        auto indexes_r = get_indexes(arr_r_r, r);
        auto indexes_z = get_indexes(arr_z_r, z);
        auto nr = arr_r_r.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = arr_r_r[indexes_r.first]; double_t r1 = arr_r_r[indexes_r.second];
        double_t z0 = arr_z_r[indexes_z.first]; double_t z1 = arr_z_r[indexes_z.second];

        double_t eps = (r - r0) / (r1 - r0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements_r[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_E_2D[time_index](element_rib));
        auto ans2D = BasisFunction::count_2D(q, eps, khi);
        ans[0] = -ans2D * y / r; ans[1] = ans2D * x / r;
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    delete fl;
    return ans;
}

vector3D 
DirectTask::get_EMF_at_axisymmetric(double_t x, double_t y, double_t z, double_t t) {
    if (_E_2D.size() == 0) calculate_intensity_of_electromagnetic(_A_2D, _E_2D);
    auto ans = get_E_at_axisymmetric(x, y, z, t);
    ans[0] *= 2.0 * _pi * induction_loop_radius;
    ans[1] *= 2.0 * _pi * induction_loop_radius;
    ans[2] *= 2.0 * _pi * induction_loop_radius;
    return ans;
}

vector3D 
DirectTask::get_A_at_anomalous_with_index(double_t x, double_t y, double_t z, double_t t, size_t i) {
    if (i > _mesh3D.size()) throw new std::runtime_error("Index out of 3D solutions amount.");
    FileLogger* fl = new FileLogger();
    auto& time = _time_mesh.get_time_nodes_ref();
    auto& x_coord = _mesh3D[i].get_x_coordinates_ref();
    auto& y_coord = _mesh3D[i].get_y_coordinates_ref();
    auto& z_coord = _mesh3D[i].get_z_coordinates_ref();
    auto& elements = _mesh3D[i].get_local_elements_ref();

    vector3D ans{ 0.0, 0.0, 0.0 };
    try {
        if (x < x_coord.front() or x_coord.back() < x or
            y < y_coord.front() or y_coord.back() < y or
            z < z_coord.front() or z_coord.back() < z)
            throw new std::runtime_error("Point out of space area.");
        size_t time_index(0);
        if (time.size() > 1 and (t < time.front() or time.back() < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != time[time_index]) ++time_index;

        auto indexes_x = get_indexes(x_coord, x);
        auto indexes_y = get_indexes(y_coord, y);
        auto indexes_z = get_indexes(z_coord, z);
        auto nx = x_coord.size() - 1;
        auto nxy = nx * (y_coord.size() - 1);
        auto element_index = indexes_x.first + indexes_y.first * nx + indexes_z.first * nxy;

        double_t x0 = x_coord[indexes_x.first]; double_t x1 = x_coord[indexes_x.second];
        double_t y0 = y_coord[indexes_y.first]; double_t y1 = y_coord[indexes_y.second];
        double_t z0 = z_coord[indexes_z.first]; double_t z1 = z_coord[indexes_z.second];

        double_t eps = (x - x0) / (x1 - x0); double_t nu = (y - y0) / (y1 - y0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_A_3D[i][time_index](element_rib));
        q = { q[0], q[3], q[8], q[11],
              q[1], q[2], q[9], q[10],
              q[4], q[5], q[6], q[7] };
        ans = BasisFunction::count_3D(q, eps, nu, khi);
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    delete fl;
    return ans;
}

vector3D 
DirectTask::get_E_at_anomalous_with_index(double_t x, double_t y, double_t z, double_t t, size_t i) {
    if (i > _mesh3D.size()) throw new std::runtime_error("Index out of 3D solutions amount.");
    if (_E_3D.size() == 0) _E_3D.push_back(std::vector<GlobalVector>());
    if (_E_3D[i].size() == 0) calculate_intensity_of_electromagnetic(_A_3D[i], _E_3D[i]);
    FileLogger* fl = new FileLogger();
    auto& time = _time_mesh.get_time_nodes_ref();
    auto& x_coord = _mesh3D[i].get_x_coordinates_ref();
    auto& y_coord = _mesh3D[i].get_y_coordinates_ref();
    auto& z_coord = _mesh3D[i].get_z_coordinates_ref();
    auto& elements = _mesh3D[i].get_local_elements_ref();

    vector3D ans{ 0.0, 0.0, 0.0 };
    try {
        if (x < x_coord.front() or x_coord.back() < x or
            y < y_coord.front() or y_coord.back() < y or
            z < z_coord.front() or z_coord.back() < z)
            throw new std::runtime_error("Point out of space area.");
        size_t time_index(0);
        if (time.size() > 1 and (t < time.front() or time.back() < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != time[time_index]) ++time_index;

        auto indexes_x = get_indexes(x_coord, x);
        auto indexes_y = get_indexes(y_coord, y);
        auto indexes_z = get_indexes(z_coord, z);
        auto nx = x_coord.size() - 1;
        auto nxy = nx * (y_coord.size() - 1);
        auto element_index = indexes_x.first + indexes_y.first * nx + indexes_z.first * nxy;

        double_t x0 = x_coord[indexes_x.first]; double_t x1 = x_coord[indexes_x.second];
        double_t y0 = y_coord[indexes_y.first]; double_t y1 = y_coord[indexes_y.second];
        double_t z0 = z_coord[indexes_z.first]; double_t z1 = z_coord[indexes_z.second];

        double_t eps = (x - x0) / (x1 - x0); double_t nu = (y - y0) / (y1 - y0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_E_3D[i][time_index](element_rib));
        q = { q[0], q[3], q[8], q[11],
              q[1], q[2], q[9], q[10],
              q[4], q[5], q[6], q[7] };
        ans = BasisFunction::count_3D(q, eps, nu, khi);
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    delete fl;
    return ans;
}

vector3D 
DirectTask::get_EMF_at_anomalous_with_index(double_t x, double_t y, double_t z, double_t t, size_t i) {
    if (i > _mesh3D.size()) throw new std::runtime_error("Index out of 3D solutions amount.");
    if (_E_3D.size() == 0) _E_3D.push_back(std::vector<GlobalVector>());
    if (_E_3D[i].size() == 0) calculate_intensity_of_electromagnetic(_A_3D[i], _E_3D[i]);
    auto ans = get_E_at_axisymmetric(x, y, z, t);
    ans[0] *= 2.0 * _pi * induction_loop_radius;
    ans[1] *= 2.0 * _pi * induction_loop_radius;
    ans[2] *= 2.0 * _pi * induction_loop_radius;
    return ans;
}

[[maybe_unused]]
std::variant<double_t, vector3D> 
DirectTask::get_A_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector) {
    //double_t r = sqrt(x * x + y * y);
    //auto value = 0.0; // FEM2D::instance->get_A_at(r, z, t);
    //double_t Ax = -value * y / r;
    //double_t Ay =  value * x / r;
    //auto fems3D_ptr = DirectTask::fems3d_instances;
    //if (!fems3D_ptr or fems3D_ptr->size() == 0) return value;
    //else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
    //    auto vector_i = fem3D->get_A_at(x, y, z, t);
    //    Ax += vector_i[0];
    //    Ay += vector_i[1];
    //    return vector3D{ Ax, Ay, 0.0 };
    //}
    return vector3D{ 0.0, 0.0, 0.0 };
}

[[maybe_unused]]
std::variant<double_t, vector3D> 
DirectTask::get_E_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector) {
    //double_t r = sqrt(x * x + y * y);
    //auto value = DirectTask::fem2d_instance->get_E_at(r, z, t);
    //double_t Ex = -value * y / r; double_t Ey =  value * x / r;
    //auto fems3D_ptr = DirectTask::fems3d_instances;
    //if (!fems3D_ptr or fems3D_ptr->size() == 0) {
    //    if (return_as_vector) return vector3D{ Ex, Ey, 0.0 };
    //    else return value;
    //}
    //else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
    //    auto vector_i = fem3D->get_E_at(x, y, z, t);
    //    Ex += vector_i[0];
    //    Ey += vector_i[1];
    //    return vector3D{ Ex, Ey, 0.0 };
    //}
    return vector3D{ 0.0, 0.0, 0.0 };
}

[[maybe_unused]]
vector3D 
DirectTask::get_A(double_t x, double_t y, double_t z, double_t t) {
    // Get A from axisymmetric solution.
    vector3D ans = get_A_at_axisymmetric(x, y, z, t);
    // Get A from every anomalous solution.
    if (_fem3D and _fem3D->size() > 0) for (size_t i(0); i < _fem3D->size(); ++i) {
        auto vector_i = get_A_at_anomalous_with_index(x, y, z, t, i);
        ans[0] += vector_i[0];
        ans[1] += vector_i[1];
        ans[2] += vector_i[2];
    }
    return ans;
}

vector3D 
DirectTask::get_E(double_t x, double_t y, double_t z, double_t t) {
    // Get E from axisymmetric solution.
    vector3D ans = get_E_at_axisymmetric(x, y, z, t);
    // Get E from every anomalous solution.
    if (_fem3D and _fem3D->size() > 0) for (size_t i(0); i < _fem3D->size(); ++i) {
        auto vector_i = get_E_at_anomalous_with_index(x, y, z, t, i);
        ans[0] += vector_i[0];
        ans[1] += vector_i[1];
        ans[2] += vector_i[2];
    }
    return ans;
}

vector3D 
DirectTask::get_EMF(double_t x, double_t y, double_t z, double_t t) {
    // Get EMF from axisymmetric solution.
    vector3D ans = get_EMF_at_axisymmetric(x, y, z, t);
    // Get EMF from every anomalous solution.
    if (_fem3D and _fem3D->size() > 0) for (size_t i(0); i < _fem3D->size(); ++i) {
        auto vector_i = get_EMF_at_anomalous_with_index(x, y, z, t, i);
        ans[0] += vector_i[0];
        ans[1] += vector_i[1];
        ans[2] += vector_i[2];
    }
    return ans;
}

[[maybe_unused]]
vector3D 
DirectTask::get_E(double_t x, double_t y, double_t z, size_t index_t) {
    //double_t r = sqrt(x * x + y * y);
    //auto value = DirectTask::fem2d_instance->get_E_at(r, z, index_t);
    //double_t Ex = -value * y / r; double_t Ey = value * x / r; double_t Ez = 0.0;
    //auto fems3D_ptr = DirectTask::fems3d_instances;
    //if (!fems3D_ptr or fems3D_ptr->size() == 0) return vector3D{ Ex, Ey, Ez };
    //else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
    //    auto vector_i = fem3D->get_E_at(x, y, z, index_t); // ACHTUNG!!!!
    //    Ex += vector_i[0];
    //    Ey += vector_i[1];
    //    Ez += vector_i[2];
    //}
    //return vector3D{ Ex, Ey, Ez };
    return vector3D{ 0.0, 0.0, 0.0 };
}

[[maybe_unused]]
vector3D 
DirectTask::get_EMF(double_t x, double_t y, double_t z, size_t index_t)
{
    return vector3D();
}

// Questionable algorithm.
std::pair<double_t, bool> 
DirectTask::select_previous_sigma_at(double_t x, double_t y, double_t z) {
    double_t current_sigma = self_instance->_mesh2D.get_sigma_at(x, y, z);
    
    if (!self_instance->_mesh3D.empty()) for (size_t i(0); i < self_instance->_mesh3D.size() - 1; ++i) {
        auto sigma_an = self_instance->_mesh3D[i].get_sigma_at(x, y, z);
        if (sigma_an != current_sigma)
            return { current_sigma, true };
    }


    //if (!self_instance->_mesh3D.empty()) for (auto& mesh3d : self_instance->_mesh3D) {
    //    auto sigma_an = mesh3d.get_sigma_at(x, y, z);
    //    if (sigma_an != current_sigma)
    //        return { current_sigma, true };
    //}
    
    return {current_sigma, false};
}

void 
DirectTask::build_axisymmetric_mesh(const AreaBuffer2D& area_buffer, const DirectTaskInfoBuffer& info_buffer) {
    CylindricalBuilder mesh_builder_2D(area_buffer, info_buffer);
    _mesh2D = mesh_builder_2D.generate();
    MeshWriter::write_2D_mesh(&_mesh2D);
}

void 
DirectTask::build_anomalous_mesh(const AreaBuffer3D& anomaly, const DirectTaskInfoBuffer& info_buff, size_t anomaly_num) {
    CartesianBuilder mesh_builder_3D(anomaly, info_buff); auto mesh_3D = mesh_builder_3D.generate();
    _mesh3D.push_back(mesh_3D);
    //MeshWriter::write_3D_mesh(&mesh_3D, anomaly_num);
}

void 
DirectTask::build_time_mesh(const TimeBuffer& time_buff, const DirectTaskInfoBuffer& info_buffer) {
    TimeBuilder time_builder; 
    _time_mesh = time_builder.generate(time_buff, info_buffer);
    MeshWriter::write_time_mesh(&_time_mesh);
}

void 
DirectTask::calculate_axisymmetric_field(ISolver* solver) {
    FileLogger* fl = new FileLogger();
    try {
        fl->write_default_message("DirectTask: calculating axisymmetric field begun.");
        _fem2D = new FEM2D(&_mesh2D, &_time_mesh, _equation_type, _time_scheme, _time_basis);
        _fem2D->set_solver(solver);
        _fem2D->solve(induction_loop_radius, electric_current_density);
        //_fem2D->calculate_intensity_of_electromagnetic_field(_time_basis);
        _fem2D->write_answer(); // ! Parallel
        //DirectTask::fem2d_instance = _fem2D;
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

void 
DirectTask::calculate_anomalous_field(ISolver* solver, size_t task_number) {
    FileLogger* fl = new FileLogger();
    try {
        if (!_fem3D) _fem3D = new std::vector<FEM3D>();
        fl->write_default_message("DirectTask: calculating anomaly field begun.");
        FEM3D* fem3D = new FEM3D(&_mesh3D[task_number], &_time_mesh, _equation_type, _time_scheme, _time_basis);
        fem3D->set_solver(solver);
        fem3D->solve();
        //fem3D->calculate_intensity_of_electromagnetic_field(_time_basis);
        fem3D->write_answer();
        //fem3D->measure_intensity_of_anomalious_field(*_receivers, &_time_mesh);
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

[[maybe_unused]]
void 
DirectTask::measure_potential_of_electromagnetic_field() {
}


void
DirectTask::measure_intensity_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto& receiver_i = _receivers->at(i);
                auto vect = get_E(receiver_i.x, receiver_i.y, receiver_i.z, time_sec);
                auto ans = sqrt(vect[0] * vect[0] + vect[1] * vect[1] + vect[2] * vect[2]);
                values.push_back(ans);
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

void 
DirectTask::measure_EMF_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto& receiver_i = _receivers->at(i);
                auto vect = get_EMF(receiver_i.x, receiver_i.y, receiver_i.z, time_sec);
                auto ans = sqrt(vect[0] * vect[0] + vect[1] * vect[1] + vect[2] * vect[2]);
                values.push_back(ans);
            }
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

void DirectTask::write_last_anomaly_measures() {
    std::ofstream fout("Data\\Output\\Measures\\EF1.txt");
    auto& times = _time_mesh.get_time_nodes_ref();
    auto last_anomaly_index = _fem3D->size() - 1;
    for (auto& ti : times) {
        fout << std::scientific << std::setprecision(15) << ti << " ";
        for (auto receiver = _receivers->begin(); receiver != _receivers->end(); receiver++) {
            auto v = get_E_at_anomalous_with_index(receiver->x, receiver->y, receiver->z, ti, last_anomaly_index);
            auto to_write = sqrt(v[0] * v[0] + v[1] * v[1]);
            fout << std::scientific << std::setprecision(15) << to_write << " ";
        }
        fout << std::endl;
    }
    fout.close();
}
