#include "FEM2D.h"

const std::string FEM2D::_output_path = "Data\\Output\\AxisymmetricProblem\\";

void 
FEM2D::solve_parabolic(double_t induction_loop_radius, double_t electric_current_density) {
    FileLogger* fl = new FileLogger();
    try {
        auto& local_elements = _mesh2D->get_local_elements_ref();
        auto& points = _mesh2D->get_points_ref();
        auto& time = _time_mesh->get_time_nodes_ref();
        solve_elliptical(induction_loop_radius, electric_current_density, 0.0);
        GlobalMatrix G; G.generate_portrait(local_elements, points.size()); G.fillG(local_elements, points);
        GlobalMatrix Mrr; Mrr.copy_portrait(G); Mrr.fillMrr(local_elements, points);
        // Matrix of mass for time partition.
        GlobalMatrix M; M.copy_portrait(G); M.fillM(local_elements, points);
        for (size_t i(1); i < time.size(); ++i) {
            GlobalMatrix A; A = G + Mrr;
            GlobalVector b(points.size());
            _time_scheme->apply(A, M, b, _mesh2D, _time_mesh, &_solutions, i);
            commit_boundary_condition(A, b, time[i]);
            std::cout << double(i + 1) / time.size() * 100.0 << "% ";
            auto x = _solver->solve(A, b);
            _solutions.push_back(x);
        }
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_parabolic. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_parabolic. " + std::string(ex.what()));
    }
    delete fl;
}

void 
FEM2D::solve_elliptical(double_t induction_loop_radius, double_t electric_current_density, double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto& local_elements = _mesh2D->get_local_elements_ref();
        auto& points = _mesh2D->get_points_ref();
        GlobalMatrix A; A.generate_portrait(local_elements, points.size());
        GlobalVector b(points.size());
        GlobalMatrix G; G.copy_portrait(A); G.fillG(local_elements, points);
        GlobalMatrix Mrr; Mrr.copy_portrait(A); Mrr.fillMrr(local_elements, points);
        A = G + Mrr;
        b.fill(local_elements, points, time, induction_loop_radius, electric_current_density);
        commit_boundary_condition(A, b, time);
        if (_solver == nullptr_t()) throw new std::runtime_error("Solver set as null pointer.");
        auto x = _solver->solve(A, b);
        _solutions.push_back(x);
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    delete fl;
}

void 
FEM2D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto& borders = _mesh2D->get_borders_ref();
        auto& points = _mesh2D->get_points_ref();
        for (const auto& border : borders) {
            switch (border.border_type) {
            case 1:
                m._di[border.edge_points.first] *= 10e+20;
                v._values[border.edge_points.first] += Functions::BoundaryI(points[border.edge_points.first].r,
                    points[border.edge_points.first].z,
                    time) * 10e+20;
                m._di[border.edge_points.second] *= 10e+20;
                v._values[border.edge_points.second] += Functions::BoundaryI(points[border.edge_points.first].r,
                    points[border.edge_points.second].z,
                    time) * 10e+20;
                break;
            case 2: case 3: default:
                throw std::runtime_error("Only I-boundary commit is possible.");
            }
        }
    }
    catch (std::runtime_error& rt) {
        fl->write_alert_message("Runtime error at FEM2D::commit_boundary_condition: " + std::string(rt.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::commit_boundary_condition: " + std::string(ex.what()));
    }
    delete fl;
}

[[deprecated]]
void 
FEM2D::calculate_intensity_of_electromagnetic_1() {
    auto& _time = _time_mesh->get_time_nodes_ref();
    GlobalVector zeros(_A[0].get_size());
    _E.push_back(zeros);
    for (size_t i(1); i < _time.size(); ++i) {
        double_t delt_t(_time[i] - _time[i - 1]);
        _E.push_back(1.0 / delt_t * (_A[i - 1] - _A[i]));
    }
}

[[deprecated]]
void 
FEM2D::calculate_intensity_of_electromagnetic_2() {
    auto& _time = _time_mesh->get_time_nodes_ref();
    GlobalVector zeros(_A[0].get_size());
    _E.push_back(zeros);
    _E.push_back(zeros);
    for (size_t i(2); i < _time.size(); ++i) {
        double_t delt_t(     _time[i] - _time[i - 2]);
        double_t delt_t0(    _time[i] - _time[i - 1]);
        double_t delt_t1(_time[i - 1] - _time[i - 2]);
        double_t k((delt_t0 + delt_t) / (delt_t0 * delt_t));
        double_t k1(-1.0 * delt_t / (delt_t0 * delt_t1));
        double_t k2(delt_t0 / (delt_t1 * delt_t));
        _E.push_back(-1.0 * (k2 * _A[i - 2] + k1 * _A[i - 1] + k * _A[i]));
    }
}

[[deprecated]]
void 
FEM2D::calculate_intensity_of_electromagnetic_3() {
    auto& _time = _time_mesh->get_time_nodes_ref();
    GlobalVector zeros(_A[0].get_size());
    _E.push_back(zeros);
    _E.push_back(zeros);
    _E.push_back(zeros);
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
        _E.push_back(-1.0 * (k3 * _A[i - 3] + k2 * _A[i - 2] + k1 * _A[i - 1] + k * _A[i]));
    }
}

void 
FEM2D::solve(double_t induction_loop_radius, double_t electric_current_density) {
    switch (_equation_type) {
    case EquationType::Elliptical: solve_elliptical(induction_loop_radius, electric_current_density); break;
    case EquationType::Parabolic:  solve_parabolic(induction_loop_radius, electric_current_density);  break;
    case EquationType::Hyperbolic: throw std::runtime_error("The solution of hyperbolic task is unnecessary.");
    default: break;
    }
    _A = _solutions;
}

// Calculate with time scheme.
[[deprecated]]
void 
FEM2D::calculate_intensity_of_electromagnetic_field() {
    auto& _time = _time_mesh->get_time_nodes_ref();
    auto current_time_iter = _time.begin();
    for (size_t i(1); i < _solutions.size() - 1; ++i) {
        current_time_iter++;
        double_t delt_h_l(*current_time_iter - *(current_time_iter - 1));
        double_t delt_h_r(*(current_time_iter + 1) - *current_time_iter);
        GlobalVector current_E(_solutions[i].get_size());
        for (size_t j(0); j < _solutions[i].get_size(); ++j)
            current_E(j) = -1.0 * ((_A[i + 1](j) - _A[i - 1](j) / (delt_h_l + delt_h_r)));
        _E.push_back(current_E);
    }
    double_t delt_h(*(current_time_iter + 1) - *current_time_iter);
    GlobalVector last_E((*(_solutions.end() - 1)).get_size());
    for (size_t j(0); j < (*(_solutions.end() - 1)).get_size(); ++j)
        last_E(j) = -1.0 * (((*(_A.end() - 1))(j) - (*(_A.end() - 2))(j) / delt_h));
    _E.push_back(last_E);
}

[[deprecated]]
void 
FEM2D::calculate_intensity_of_electromagnetic_field(uint16_t time_basis) {
    switch (time_basis) {
    //case 1: calculate_intensity_of_electromagnetic_1(); break;
    //case 2: calculate_intensity_of_electromagnetic_2(); break;
    //case 3: calculate_intensity_of_electromagnetic_3(); break;
    default: throw std::runtime_error("Unexpected basis: " + std::to_string(time_basis));
    }
}

[[maybe_unused]]
void 
FEM2D::console_write_answer() {
    std::cout << "Solutions amount: " << _solutions.size() << std::endl;
    for (size_t i(0); i < _solutions.size(); ++i) {
        std::cout << "Solution: " << i << std::endl;
        for (size_t j(0); j < _solutions[i].get_size(); ++j)
            std::cout << std::scientific << std::setprecision(15) << _solutions[i](j)<< std::endl;
    }
}

[[maybe_unused]]
void 
FEM2D::write_test_output_at_every_time(double_t r, double_t z) {
    auto elements = _mesh2D->get_local_elements();
    auto points = _mesh2D->get_points();
    auto times = _time_mesh->get_time_nodes();
    double_t quadric_diff(0.0);
    for (auto time_iter : times) {
        std::cout << std::fixed << "Time: " << time_iter << std::endl;
        auto num_ans = get_soluton_at(r, z, time_iter);
        std::cout << std::scientific << std::setprecision(15) << "A(" << r << ", " << z << ") = " << num_ans << std::endl;
        auto theor_ans = Functions::U(r, z, time_iter);
        quadric_diff += pow(theor_ans - num_ans, 2);
        std::cout << std::endl;
    }
    quadric_diff = sqrt(quadric_diff) / _time_mesh->get_time_nodes().size();
    std::cout << "Average quadric difference: " << quadric_diff << std::endl;
}

[[maybe_unused]]
double_t 
FEM2D::get_soluton_at(double_t r, double_t z, double_t t) {
    auto& r_coord = _mesh2D->get_r_coordinates_ref();
    auto& z_coord = _mesh2D->get_z_coordinates_ref();
    auto& elements = _mesh2D->get_local_elements_ref();
    auto& points = _mesh2D->get_points_ref();
    auto& time = _time_mesh->get_time_nodes_ref();

    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    try {
        if (r < points.begin()->r or (points.end() - 1)->r < r or
            z < points.begin()->z or (points.end() - 1)->z < z)
            throw new std::runtime_error("Point out of space area.");
        size_t time_index(0);
        if (time.size() > 1 and (t < time.front() or time.back() < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != time[time_index]) ++time_index;

        auto indexes_r = get_indexes(r_coord, r);
        auto indexes_z = get_indexes(z_coord, z);
        auto nr = r_coord.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = r_coord[indexes_r.first]; double_t r1 = r_coord[indexes_r.second];
        double_t z0 = z_coord[indexes_z.first]; double_t z1 = z_coord[indexes_z.second];

        double_t eps = (r - r0) / (r1 - r0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_solutions[time_index](element_rib));
        ans = BasisFunction::count_2D(q, eps, khi);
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

[[maybe_unused]]
double_t 
FEM2D::get_A_at(double_t r, double_t z, double_t t) {
    auto& points = _mesh2D->get_points_ref();
    auto& elements = _mesh2D->get_local_elements_ref();
    auto& time = _time_mesh->get_time_nodes_ref();
    auto& r_coord = _mesh2D->get_r_coordinates_ref();
    auto& z_coord = _mesh2D->get_z_coordinates_ref();

    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    try {
        if (r <= points.front().r or points.back().r <= r or
            z <= points.front().z or points.back().z <= z) return 0.0;
        size_t time_index(0);
        if (time.size() > 1 and (t < time.front() or time.back() < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != time[time_index]) ++time_index;

        auto indexes_r = get_indexes(r_coord, r);
        auto indexes_z = get_indexes(z_coord, z);
        auto nr = r_coord.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = r_coord[indexes_r.first]; double_t r1 = r_coord[indexes_r.second];
        double_t z0 = z_coord[indexes_z.first]; double_t z1 = z_coord[indexes_z.second];

        double_t eps = (r - r0) / (r1 - r0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_A[time_index](element_rib));
        ans = BasisFunction::count_2D(q, eps, khi);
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

[[deprecated]]
double_t 
FEM2D::get_E_at(double_t r, double_t z, double_t t) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto& elements_r = _mesh2D->get_local_elements_ref();
    auto& arr_r_r = _mesh2D->get_r_coordinates_ref();
    auto& arr_z_r = _mesh2D->get_z_coordinates_ref();
    auto& time_r = _time_mesh->get_time_nodes_ref();

    try {
        if (r == 0.0 or r <= arr_r_r.front() or arr_r_r.back() <= r or
            z <= arr_z_r.front() or arr_z_r.back() <= z) return 0.0;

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
        for (const auto& element_rib : element.area) q.push_back(_E[time_index](element_rib));
        ans = BasisFunction::count_2D(q, eps, khi);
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

[[deprecated]]
double_t 
FEM2D::get_E_at(double_t r, double_t z, size_t index_t) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto& elements = _mesh2D->get_local_elements_ref();
    auto& arr_r = _mesh2D->get_r_coordinates_ref();
    auto& arr_z = _mesh2D->get_z_coordinates_ref();
    try {
        if (r == 0.0 or r <= arr_r.front() or arr_r.back() <= r
                     or z <= arr_z.front() or arr_z.back() <= z) return 0.0;

        auto indexes_r = get_indexes(arr_r, r);
        auto indexes_z = get_indexes(arr_z, z);
        auto nr = arr_r.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = arr_r[indexes_r.first]; double_t r1 = arr_r[indexes_r.second];
        double_t z0 = arr_z[indexes_z.first]; double_t z1 = arr_z[indexes_z.second];

        double_t eps = (r - r0) / (r1 - r0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_E[index_t](element_rib));
        ans = BasisFunction::count_2D(q, eps, khi);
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

[[deprecated]]
double_t 
FEM2D::get_EMF_at(double_t r, double_t z, double_t t) {
    return double_t();
}

[[maybe_unused]]
double_t FEM2D::get_B_at(double_t r, double_t z, double_t t) {
    return double_t();
}

[[maybe_unused]]
double_t FEM2D::get_H_at(double_t r, double_t z, double_t t) {
    return double_t();
}

[[deprecated]]
// Shall I use it at DirecSolver or Mesh2(3)D?
double_t FEM2D::get_sigma_at(double_t r, double_t z) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto& r_coord = _mesh2D->get_r_coordinates_ref();
    auto& elements_r = _mesh2D->get_local_elements_ref();
    auto& arr_r_r = _mesh2D->get_r_coordinates_ref();
    auto& arr_z_r = _mesh2D->get_z_coordinates_ref();
    auto& points_r = _mesh2D->get_points_ref();
    try {
        if (r <= points_r.front().r or points_r.back().r <= r or
            z <= points_r.front().z or points_r.back().z <= z)
            throw new std::runtime_error("Point out of space area.");

        auto indexes_r = get_indexes(arr_r_r, r);
        auto indexes_z = get_indexes(arr_z_r, z);
        auto nr = r_coord.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;
        ans = elements_r[element_index].sigma;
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