#include "FEM3D.h"

#include <filesystem>

const std::string FEM3D::_output_path = "Data\\Output\\AxisymmetricProblem\\";

std::pair<size_t, size_t> get_indexes(const std::vector<double_t>& points, double_t value) {
    std::pair<size_t, size_t> ans;
    if (points.empty()) return std::pair<size_t, size_t> {ULLONG_MAX, ULLONG_MAX};
    if (value == points.front()) return std::pair<size_t, size_t> {0, 1};
    if (value == points.back()) return std::pair<size_t, size_t> {points.size() - 2, points.size() - 1};
    auto index = std::lower_bound(points.begin(), points.end(), value) - points.begin();
    return std::pair<size_t, size_t> {index - 1, index};
}

void FEM3D::solve_parabolic() {
    FileLogger* fl = new FileLogger();
    try {
        //solve_elliptical(_time_mesh->get_time_nodes()[0]);
        auto& local_elements_r = _mesh3D->get_local_elements_ref();
        auto& points_r = _mesh3D->get_points_ref();
        auto& ribs_r = _mesh3D->get_ribs_ref();
        auto& time_r = _time_mesh->get_time_nodes_ref();
        
        // Solution of elliptical task at the beginning.
        GlobalVector zeros(ribs_r.size());
        _solutions.push_back(zeros);

        GlobalMatrix G; G.generate_portrait(local_elements_r, ribs_r.size());
        G.fillG(local_elements_r, points_r, ribs_r);
        GlobalMatrix M; M.copy_portrait(G); M.fillM(local_elements_r, points_r, ribs_r);

        for (size_t i(1); i < _time_mesh->get_time_nodes().size(); ++i) {
            std::cout << "Time: " << time_r[i] <<' '<< i << std::endl;
            GlobalMatrix A; A.copy(G);
            GlobalVector b(ribs_r.size()); b.fill(local_elements_r, points_r, ribs_r, time_r[i]);
            //GlobalVector b(ribs_r.size()); b.fill(local_elements, points, ribs, i);
            _time_scheme->apply(A, M, b, _mesh3D, _time_mesh, &_solutions, i);
            commit_boundary_condition(A, b, time_r[i]);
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

[[deprecated]]
void FEM3D::solve_elliptical(double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto& local_elements_r = _mesh3D->get_local_elements_ref();
        auto& points_r = _mesh3D->get_points_ref();
        auto& ribs_r = _mesh3D->get_ribs_ref();

        GlobalMatrix G; G.generate_portrait(local_elements_r, ribs_r.size());
        GlobalMatrix M; M.copy_portrait(G);
        GlobalVector b(ribs_r.size());
        fl->write_default_message("Matrix and vector generated.");
        G.fillG(local_elements_r, ribs_r);
        M.fillM(local_elements_r, ribs_r);
        b.fill(local_elements_r, ribs_r, time);
        fl->write_default_message("Matrix and vector filled values.");
        GlobalMatrix A = G;
        commit_boundary_condition(A, b, time);
        fl->write_default_message("Matrix and vector committed boundary conditions.");
        if (_solver == nullptr_t()) throw new std::runtime_error("Solver set as null pointer.");
        auto x = _solver->solve(A, b);
        //_solutions.push_back(x);
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    fl->write_pass_message("Solve elliptical finished.");
    delete fl;
}

void FEM3D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    auto& borders = _mesh3D->get_borders_ref();
    auto& points = _mesh3D->get_points_ref();
    auto& ribs = _mesh3D->get_ribs_ref();
    std::unordered_set<size_t> commited_ribs{};
    for (const auto& border : borders) {
        switch (border.border_type) {
        case 1:
            for (auto& edge : border.edges)
                if (commited_ribs.find(edge) == commited_ribs.end()) {
                    m._di[edge] *= 10e+20;
                    v(edge) = 0.0;
                    commited_ribs.insert(edge); }
            break;
        case 2: case 3: default:
            throw std::runtime_error("Only I-boundary commit is possible.");
        }
    }
}

void
FEM3D::calculate_intensity_of_electromagnetic_1() {
    auto& _time = _time_mesh->get_time_nodes_ref();
    GlobalVector zeros(_A[0].get_size());
    _E.push_back(zeros);
    for (size_t i(1); i < _time.size(); ++i) {
        double_t delt_t(_time[i] - _time[i - 1]);
        _E.push_back(delt_t * (_A[i - 1] - _A[i]));
    }
}

void
FEM3D::calculate_intensity_of_electromagnetic_2() {
    auto& _time = _time_mesh->get_time_nodes_ref();
    GlobalVector zeros(_A[0].get_size());
    _E.push_back(zeros);
    _E.push_back(zeros);
    for (size_t i(2); i < _time.size(); ++i) {
        double_t delt_t(_time[i] - _time[i - 2]);
        double_t delt_t0(_time[i] - _time[i - 1]);
        double_t delt_t1(_time[i - 1] - _time[i - 2]);
        double_t k((delt_t0 + delt_t) / (delt_t0 * delt_t));
        double_t k1(-1.0 * delt_t / (delt_t0 * delt_t1));
        double_t k2(delt_t0 / (delt_t1 * delt_t));
        _E.push_back(-1.0 * (k2 * _A[i - 2] + k1 * _A[i - 1] + k * _A[i]));
    }
}

void
FEM3D::calculate_intensity_of_electromagnetic_3() {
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



void FEM3D::solve() {
    switch (_equation_type) {
    case EquationType::Parabolic:  solve_parabolic();  break;
    case EquationType::Elliptical:
    case EquationType::Hyperbolic: throw std::runtime_error("The solution of hyperbolic task is unnecessary.");
    default: break;
    }
    _A = _solutions;
}

[[maybe_unused]]
void 
FEM3D::write_answer() {
    std::cout << "3D ans too big. We don't need to write it." << std::endl;
}

[[deprecated]]
void 
FEM3D::write_test_output_at_every_time(double_t x, double_t y, double_t z) {
    auto elements = _mesh3D->get_local_elements();
    auto ribs = _mesh3D->get_ribs();
    auto times = _time_mesh->get_time_nodes();
    vector3D quadric_diff{ 0.0, 0.0, 0.0 };
    for (auto time_iter : times) {
        std::cout << "Time: " << time_iter << std::endl;
        auto vector_num_ans = get_soluton_at(x, y, z, time_iter);
        std::cout << "A(" << x << ", " << y << ", " << z << ") = ("
            << vector_num_ans[0] << ", " << vector_num_ans[1] << ", " << vector_num_ans[2] << ")" << std::endl;
        auto vector_theor_ans = Functions::A(x, y, z, time_iter);
        quadric_diff[0] += pow(vector_theor_ans[0] - vector_num_ans[0], 2);
        quadric_diff[1] += pow(vector_theor_ans[1] - vector_num_ans[1], 2);
        quadric_diff[2] += pow(vector_theor_ans[2] - vector_num_ans[2], 2);
        std::cout << std::endl;
    }
    quadric_diff[0] = sqrt(quadric_diff[0]) / _time_mesh->get_time_nodes().size();
    quadric_diff[1] = sqrt(quadric_diff[1]) / _time_mesh->get_time_nodes().size();
    quadric_diff[2] = sqrt(quadric_diff[2]) / _time_mesh->get_time_nodes().size();
    std::cout << "Average quadric difference: " << quadric_diff[0] << " "
                                                << quadric_diff[1] << " "
                                                << quadric_diff[2] << std::endl;
}

[[deprecated]]
void
FEM3D::calculate_intensity_of_electromagnetic_field(uint16_t time_basis) {
    switch (time_basis) {
    //case 1: calculate_intensity_of_electromagnetic_1(); break;
    //case 2: calculate_intensity_of_electromagnetic_2(); break;
    //case 3: calculate_intensity_of_electromagnetic_3(); break;
    default: throw std::runtime_error("Unexpected basis: " + std::to_string(time_basis));
    }
}

[[deprecated]]
void
FEM3D::calculate_intensity_of_electromagnetic_field() {
    auto _time = _time_mesh->get_time_nodes();
    _A = _solutions;
    GlobalVector zeros(_A[0].get_size());
    _E.push_back(zeros);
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
vector3D 
FEM3D::get_soluton_at(double_t x, double_t y, double_t z, double_t t) {
    FileLogger* fl = new FileLogger();
    vector3D ans{ 0.0, 0.0, 0.0 };
    auto elements = _mesh3D->get_local_elements();
    try {
        if (x < _mesh3D->get_points().begin()->x or (_mesh3D->get_points().end() - 1)->x < x or
            y < _mesh3D->get_points().begin()->y or (_mesh3D->get_points().end() - 1)->y < y or
            z < _mesh3D->get_points().begin()->z or (_mesh3D->get_points().end() - 1)->z < z)
            throw new std::runtime_error("Point out of space area.");
        size_t time_index(0);
        if (_time_mesh->get_time_nodes().size() > 1 and 
            (t < *_time_mesh->get_time_nodes().begin() or *(_time_mesh->get_time_nodes().end() - 1) < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != _time_mesh->get_time_nodes()[time_index]) ++time_index;
        
        auto indexes_x = get_indexes(_mesh3D->get_x_coordinates(), x);
        auto indexes_y = get_indexes(_mesh3D->get_y_coordinates(), y);
        auto indexes_z = get_indexes(_mesh3D->get_z_coordinates(), z);
        auto nx = _mesh3D->get_x_coordinates().size() - 1;
        auto nxy = nx * (_mesh3D->get_y_coordinates().size() - 1);
        auto element_index = indexes_x.first + indexes_y.first * nx + indexes_z.first * nxy;

        double_t x0 = _mesh3D->get_x_coordinates()[indexes_x.first]; double_t x1 = _mesh3D->get_x_coordinates()[indexes_x.second];
        double_t y0 = _mesh3D->get_y_coordinates()[indexes_y.first]; double_t y1 = _mesh3D->get_y_coordinates()[indexes_y.second];
        double_t z0 = _mesh3D->get_z_coordinates()[indexes_z.first]; double_t z1 = _mesh3D->get_z_coordinates()[indexes_z.second];

        double_t eps = (x - x0) / (x1 - x0); double_t nu = (y - y0) / (y1 - y0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_solutions[time_index](element_rib));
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
    fl->write_pass_message("Written solution at: " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(z) + " " + std::to_string(t));
    delete fl;
    return ans;
}

[[maybe_unused]]
vector3D 
FEM3D::get_A_at(double_t x, double_t y, double_t z, double_t t) {
    FileLogger* fl = new FileLogger();
    auto& time = _time_mesh->get_time_nodes_ref();
    auto& x_coord = _mesh3D->get_x_coordinates_ref();
    auto& y_coord = _mesh3D->get_y_coordinates_ref();
    auto& z_coord = _mesh3D->get_z_coordinates_ref();

    vector3D ans{ 0.0, 0.0, 0.0 };
    auto elements = _mesh3D->get_local_elements();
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
        for (const auto& element_rib : element.area) q.push_back(_solutions[time_index](element_rib));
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

//[[deprecated]]
//vector3D 
//FEM3D::get_E_at(double_t x, double_t y, double_t z, double_t t) {
//    FileLogger* fl = new FileLogger();
//    auto& time = _time_mesh->get_time_nodes_ref();
//    auto& x_coord = _mesh3D->get_x_coordinates_ref();
//    auto& y_coord = _mesh3D->get_y_coordinates_ref();
//    auto& z_coord = _mesh3D->get_z_coordinates_ref();
//
//    vector3D ans{ 0.0, 0.0, 0.0 };
//    auto elements = _mesh3D->get_local_elements();
//    try {
//        if (x < x_coord.front() or x_coord.back() < x or
//            y < y_coord.front() or y_coord.back() < y or
//            z < z_coord.front() or z_coord.back() < z)
//            throw new std::runtime_error("Point out of space area.");
//        size_t time_index(0);
//        if (time.size() > 1 and (t < time.front() or time.back() < t))
//            throw new std::runtime_error("Point out of time area.");
//        else while (t != time[time_index]) ++time_index;
//
//        auto indexes_x = get_indexes(x_coord, x);
//        auto indexes_y = get_indexes(y_coord, y);
//        auto indexes_z = get_indexes(z_coord, z);
//        auto nx = x_coord.size() - 1;
//        auto nxy = nx * (y_coord.size() - 1);
//        auto element_index = indexes_x.first + indexes_y.first * nx + indexes_z.first * nxy;
//
//        double_t x0 = x_coord[indexes_x.first]; double_t x1 = x_coord[indexes_x.second];
//        double_t y0 = y_coord[indexes_y.first]; double_t y1 = y_coord[indexes_y.second];
//        double_t z0 = z_coord[indexes_z.first]; double_t z1 = z_coord[indexes_z.second];
//
//        double_t eps = (x - x0) / (x1 - x0); double_t nu = (y - y0) / (y1 - y0); double_t khi = (z - z0) / (z1 - z0);
//        auto& element = elements[element_index];
//        std::vector<double_t> q{};
//        for (const auto& element_rib : element.area) q.push_back(_E[time_index](element_rib));
//        q = { q[0], q[3], q[8], q[11],
//              q[1], q[2], q[9], q[10],
//              q[4], q[5], q[6], q[7] };
//        ans = BasisFunction::count_3D(q, eps, nu, khi);
//    }
//    catch (std::runtime_error& rterr) {
//        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
//    }
//    catch (std::exception& ex) {
//        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
//    }
//    delete fl;
//    return ans;
//}

[[deprecated]]
vector3D FEM3D::get_EMF_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

[[maybe_unused]]
vector3D FEM3D::get_B_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

[[maybe_unused]]
vector3D FEM3D::get_H_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

[[deprecated]]
// Shall I use it at DirecSolver or Mesh2(3)D?
double_t 
FEM3D::get_sigma_at(double_t x, double_t y, double_t z) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto& elements = _mesh3D->get_local_elements_ref();
    auto& x_coord = _mesh3D->get_x_coordinates_ref();
    auto& y_coord = _mesh3D->get_y_coordinates_ref();
    auto& z_coord = _mesh3D->get_z_coordinates_ref();

    try {
        if (x < x_coord.front() or x_coord.back() < x or
            y < y_coord.front() or y_coord.back() < y or
            z < z_coord.front() or z_coord.back() < z)
            throw new std::runtime_error("Point out of space area.");

        auto indexes_x = get_indexes(x_coord, x);
        auto indexes_y = get_indexes(y_coord, y);
        auto indexes_z = get_indexes(z_coord, z);
        auto nx = x_coord.size() - 1;
        auto nxy = nx * (y_coord.size() - 1);
        auto element_index = indexes_x.first + indexes_y.first * nx + indexes_z.first * nxy;
        ans = elements[element_index].sigma;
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
void 
FEM3D::measure_intensity_of_anomalious_field(const std::vector<Receiver>& receivers, TimeMesh* time_mesh) {
    std::ofstream fout("Data\\Output\\Measures\\EF1.txt");
    auto& times = time_mesh->get_time_nodes_ref();
    for (auto& ti : times) {
        fout << std::scientific << std::setprecision(15) << ti << " ";
        for (auto& receiver : receivers) {
            auto v = vector3D{ 0.0, 0.0, 0.0 }; // get_E_at(receiver.x, receiver.y, receiver.z, ti);
            auto to_write = sqrt(v[0] * v[0] + v[1] * v[1]);
                fout << std::scientific << std::setprecision(15) << to_write << " ";
        }
        fout << std::endl;
    }
    fout.close();
}