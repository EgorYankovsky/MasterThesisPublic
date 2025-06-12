#include "FEM2D.h"

#include <filesystem>

const std::string FEM2D::_output_path = "Data\\Output\\AxisymmetricProblem\\";

FEM2D* FEM2D::instance = nullptr_t();

void 
FEM2D::solve_parabolic(double_t induction_loop_radius, double_t electric_current_density) {
    FileLogger* fl = new FileLogger();
    try {
        auto local_elements = _mesh2D->get_local_elements();
        auto points = _mesh2D->get_points();

        solve_elliptical(induction_loop_radius, electric_current_density, 0.0);

        //GlobalMatrix A; A.generate_portrait(&local_elements, _mesh2D->get_points().size());

        GlobalMatrix G; G.generate_portrait(&local_elements, _mesh2D->get_points().size()); G.fillG(&local_elements, &points);
        GlobalMatrix Mrr; Mrr.copy_portrait(G); Mrr.fillMrr(&local_elements, &points);
        // Matrix of mass for time partition.
        GlobalMatrix M; M.copy_portrait(G); M.fillM(&local_elements, &points);
        //A = G + Mrr;

        
        for (size_t i(1); i < _time_mesh->get_time_nodes().size(); ++i) {
            GlobalMatrix A; A = G + Mrr;
            GlobalVector b(_mesh2D->get_points().size());
            _time_scheme->apply(A, M, b, _mesh2D, _time_mesh, &_solutions, i);
            commit_boundary_condition(A, b, _time_mesh->get_time_nodes()[i]);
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
        auto local_elements = _mesh2D->get_local_elements();
        auto points = _mesh2D->get_points();
        GlobalMatrix A; A.generate_portrait(&local_elements, _mesh2D->get_points().size());
        GlobalVector b(_mesh2D->get_points().size());
        fl->write_default_message("Matrix and vector generated.");
        
        GlobalMatrix G; G.copy_portrait(A); G.fillG(&local_elements, &points);
        GlobalMatrix Mrr; Mrr.copy_portrait(A); Mrr.fillMrr(&local_elements, &points);
        A = G + Mrr;

        b.fill(&local_elements, &points, time, induction_loop_radius, electric_current_density);
        for (size_t i(0); i < b.get_size(); ++i) if (b(i) != 0.0) std::cout << i << std::endl;

        fl->write_default_message("Matrix and vector filled values.");
        commit_boundary_condition(A, b, time);
        fl->write_default_message("Matrix and vector committed boundary conditions.");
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
    fl->write_pass_message("Solve elliptical finished.");
    delete fl;
}

void 
FEM2D::solve_hyperbolic(double_t induction_loop_radius, double_t electric_current_density) {}
/*
void 
FEM2D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    auto borders = _mesh2D->get_borders();
    auto points = _mesh2D->get_points();
    std::unordered_set<size_t> commited_points{};
    for (const auto& border : borders) {
        switch (border.border_type) {
        case 1:
            if (commited_points.find(border.edge_points.first) == commited_points.end()) {
                for (size_t j(m._ig[border.edge_points.first]); j < m._ig[border.edge_points.first + 1]; ++j) m._al[j] = 0.0;
                m._di[border.edge_points.first] = 1.0;
                for (size_t i = 0; i < m._ig.size() - 1; ++i)
                    for (size_t j = m._ig[i]; j < m._ig[i + 1]; ++j)
                        if (m._jg[j] == border.edge_points.first) {
                            m._au[j] = 0.0;
                            break;
                        }
                v._values[border.edge_points.first] = Functions::BoundaryI(points[border.edge_points.first].r,
                    points[border.edge_points.first].z,
                    time);
                commited_points.insert(border.edge_points.first);
            }

            if (commited_points.find(border.edge_points.second) == commited_points.end()) {
                for (size_t j(m._ig[border.edge_points.second]); j < m._ig[border.edge_points.second + 1]; ++j) m._al[j] = 0.0;
                m._di[border.edge_points.second] = 1.0;
                for (size_t i = 0; i < m._ig.size() - 1; ++i)
                    for (size_t j = m._ig[i]; j < m._ig[i + 1]; ++j)
                        if (m._jg[j] == border.edge_points.second) {
                            m._au[j] = 0.0;
                            break;
                        }
                v._values[border.edge_points.second] = Functions::BoundaryI(points[border.edge_points.second].r,
                    points[border.edge_points.second].z,
                    time);
                commited_points.insert(border.edge_points.second);

            }


            for (size_t i(0); i < m._ig.size() - 1; ++i)
                for (size_t j(0); j < m._ig[i + 1] - m._ig[i]; ++j) {
                    if ((border.edge_points.first == m._jg[m._ig[i] + j] or border.edge_points.second == m._jg[m._ig[i] + j]) and
                        m._al[m._ig[i] + j] != 0) {
                        auto k = -v(m._jg[m._ig[i] + j]) * m._al[m._ig[i] + j];
                        v(i) += k;
                        m._al[m._ig[i] + j] = 0;
                    }
                    if ((border.edge_points.first == i or border.edge_points.second == i) and m._au[m._ig[i] + j] != 0) {
                        auto k = -v(i) * m._au[m._ig[i] + j];
                        v(m._jg[m._ig[i] + j]) += k;
                        m._au[m._ig[i] + j] = 0;
                    }
                }
            break;
        case 2:
        case 3:
        default:
            break;
        }
    }
}*/

void 
FEM2D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    auto borders = _mesh2D->get_borders();
    auto points = _mesh2D->get_points();
    std::unordered_set<size_t> commited_points{};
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


            //if (commited_points.find(border.edge_points.first) == commited_points.end()) {
            //    for (size_t j(m._ig[border.edge_points.first]); j < m._ig[border.edge_points.first + 1]; ++j) m._al[j] = 0.0;
            //    m._di[border.edge_points.first] = 1.0;
            //    for (size_t i = 0; i < m._ig.size() - 1; ++i)
            //        for (size_t j = m._ig[i]; j < m._ig[i + 1]; ++j)
            //            if (m._jg[j] == border.edge_points.first) {
            //                m._au[j] = 0.0;
            //                break;
            //            }
            //    v._values[border.edge_points.first] = Functions::BoundaryI(points[border.edge_points.first].r,
            //        points[border.edge_points.first].z,
            //        time);
            //    commited_points.insert(border.edge_points.first);
            //}

            //if (commited_points.find(border.edge_points.second) == commited_points.end()) {
            //    for (size_t j(m._ig[border.edge_points.second]); j < m._ig[border.edge_points.second + 1]; ++j) m._al[j] = 0.0;
            //    m._di[border.edge_points.second] = 1.0;
            //    for (size_t i = 0; i < m._ig.size() - 1; ++i)
            //        for (size_t j = m._ig[i]; j < m._ig[i + 1]; ++j)
            //            if (m._jg[j] == border.edge_points.second) {
            //                m._au[j] = 0.0;
            //                break;
            //            }
            //    v._values[border.edge_points.second] = Functions::BoundaryI(points[border.edge_points.second].r,
            //        points[border.edge_points.second].z,
            //        time);
            //    commited_points.insert(border.edge_points.second);
            //
            //}


            //for (size_t i(0); i < m._ig.size() - 1; ++i)
            //    for (size_t j(0); j < m._ig[i + 1] - m._ig[i]; ++j) {
            //        if ((border.edge_points.first == m._jg[m._ig[i] + j] or border.edge_points.second == m._jg[m._ig[i] + j]) and
            //            m._al[m._ig[i] + j] != 0) {
            //            auto k = -v(m._jg[m._ig[i] + j]) * m._al[m._ig[i] + j];
            //            v(i) += k;
            //            m._al[m._ig[i] + j] = 0;
            //        }
            //        if ((border.edge_points.first == i or border.edge_points.second == i) and m._au[m._ig[i] + j] != 0) {
            //            auto k = -v(i) * m._au[m._ig[i] + j];
            //            v(m._jg[m._ig[i] + j]) += k;
            //            m._au[m._ig[i] + j] = 0;
            //        }
            //    }
            break;
        case 2:
        case 3:
        default:
            break;
        }
    }
}

void 
FEM2D::solve(double_t induction_loop_radius, double_t electric_current_density) {
    switch (_equation_type) {
    case EquationType::Elliptical: solve_elliptical(induction_loop_radius, electric_current_density); break;
    case EquationType::Parabolic:  solve_parabolic(induction_loop_radius, electric_current_density);  break;
    case EquationType::Hyperbolic: solve_hyperbolic(induction_loop_radius, electric_current_density); break;
    default: break;
    }
}

void 
FEM2D::calculate_intensity_of_electromagnetic_field() {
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

void 
FEM2D::console_write_answer() {
    std::cout << "Solutions amount: " << _solutions.size() << std::endl;
    for (size_t i(0); i < _solutions.size(); ++i) {
        std::cout << "Solution: " << i << std::endl;
        for (size_t j(0); j < _solutions[i].get_size(); ++j)
            std::cout << std::scientific << std::setprecision(15) << _solutions[i](j)<< std::endl;
    }
}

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

double_t 
FEM2D::get_soluton_at(double_t r, double_t z, double_t t) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto elements = _mesh2D->get_local_elements();
    try {
        if (r < _mesh2D->get_points().begin()->r or (_mesh2D->get_points().end() - 1)->r < r or
            z < _mesh2D->get_points().begin()->z or (_mesh2D->get_points().end() - 1)->z < z)
            throw new std::runtime_error("Point out of space area.");
        size_t time_index(0);
        if (_time_mesh->get_time_nodes().size() > 1 and
            (t < *_time_mesh->get_time_nodes().begin() or *(_time_mesh->get_time_nodes().end() - 1) < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != _time_mesh->get_time_nodes()[time_index]) ++time_index;

        auto indexes_r = get_indexes(&_mesh2D->get_r_coordinates(), r);
        auto indexes_z = get_indexes(&_mesh2D->get_z_coordinates(), z);
        auto nr = _mesh2D->get_r_coordinates().size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = _mesh2D->get_r_coordinates()[indexes_r.first]; double_t r1 = _mesh2D->get_r_coordinates()[indexes_r.second];
        double_t z0 = _mesh2D->get_z_coordinates()[indexes_z.first]; double_t z1 = _mesh2D->get_z_coordinates()[indexes_z.second];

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
    fl->write_pass_message("Written solution at: " + std::to_string(r) + " " + std::to_string(z) + " " + std::to_string(t));
    delete fl;
    return ans;
}

double_t 
FEM2D::get_A_at(double_t r, double_t z, double_t t) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto elements = _mesh2D->get_local_elements();
    try {
        if (r <= _mesh2D->get_points().begin()->r or (_mesh2D->get_points().end() - 1)->r <= r or
            z <= _mesh2D->get_points().begin()->z or (_mesh2D->get_points().end() - 1)->z <= z)
            return 0.0;
        size_t time_index(0);
        if (_time_mesh->get_time_nodes().size() > 1 and
            (t < *_time_mesh->get_time_nodes().begin() or *(_time_mesh->get_time_nodes().end() - 1) < t))
            throw new std::runtime_error("Point out of time area.");
        else while (t != _time_mesh->get_time_nodes()[time_index]) ++time_index;

        auto indexes_r = get_indexes(&_mesh2D->get_r_coordinates(), r);
        auto indexes_z = get_indexes(&_mesh2D->get_z_coordinates(), z);
        auto nr = _mesh2D->get_r_coordinates().size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = _mesh2D->get_r_coordinates()[indexes_r.first]; double_t r1 = _mesh2D->get_r_coordinates()[indexes_r.second];
        double_t z0 = _mesh2D->get_z_coordinates()[indexes_z.first]; double_t z1 = _mesh2D->get_z_coordinates()[indexes_z.second];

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
    //fl->write_pass_message("Written solution at: " + std::to_string(r) + " " + std::to_string(z) + " " + std::to_string(t));
    delete fl;
    return ans;
}

double_t FEM2D::get_E_at(double_t r, double_t z, double_t t) {
    //FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto elements = _mesh2D->get_local_elements();
    try {
        //if (r < _mesh2D->get_points().begin()->r or (_mesh2D->get_points().end() - 1)->r < r or  // ?
        //    z < _mesh2D->get_points().begin()->z or (_mesh2D->get_points().end() - 1)->z < z)    // ?
        //    return 0.0;
        if (r == 0.0) return 0.0;

        size_t time_index(0);                                                                                       // в аргументе передать не t, а index_t
        if (_time_mesh->get_time_nodes().size() > 1 and                                                             //
            (t < *_time_mesh->get_time_nodes().begin() or *(_time_mesh->get_time_nodes().end() - 1) < t))           //
            throw new std::runtime_error("Point out of time area.");                                                //
        else while (t != _time_mesh->get_time_nodes()[time_index]) ++time_index;                                    //

        auto arr_r = _mesh2D->get_r_coordinates_ref();
        auto arr_z = _mesh2D->get_z_coordinates_ref();

        auto indexes_r = get_indexes(&arr_r, r);
        auto indexes_z = get_indexes(&arr_z, z);
        auto nr = _mesh2D->get_r_coordinates().size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;

        double_t r0 = arr_r[indexes_r.first]; double_t r1 = arr_r[indexes_r.second];
        double_t z0 = arr_z[indexes_z.first]; double_t z1 = arr_z[indexes_z.second];

        double_t eps = (r - r0) / (r1 - r0); double_t khi = (z - z0) / (z1 - z0);
        auto& element = elements[element_index];
        std::vector<double_t> q{};
        for (const auto& element_rib : element.area) q.push_back(_E[time_index](element_rib));
        ans = BasisFunction::count_2D(q, eps, khi);
    }
    catch (std::runtime_error& rterr) {
        //fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
        std::cout << "Error at FEM2D::solve_elliptical. " + std::string(rterr.what());
    }
    catch (std::exception& ex) {
        //fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
        std::cout << "Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what());
    }
    //fl->write_pass_message("Written solution at: " + std::to_string(r) + " " + std::to_string(z) + " " + std::to_string(t));
    //delete fl;
    return ans;
}

double_t 
FEM2D::get_E_at(double_t r, double_t z, size_t index_t) {
    //FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto elements = _mesh2D->get_local_elements();
    try {
        //if (r < _mesh2D->get_points().begin()->r or (_mesh2D->get_points().end() - 1)->r < r or  // ?
        //    z < _mesh2D->get_points().begin()->z or (_mesh2D->get_points().end() - 1)->z < z)    // ?
        //    return 0.0;
        if (r == 0.0) return 0.0;
        
        //size_t time_index(0);                                                                                       // в аргументе передать не t, а index_t
        //if (_time_mesh->get_time_nodes().size() > 1 and                                                             //
        //    (t < *_time_mesh->get_time_nodes().begin() or *(_time_mesh->get_time_nodes().end() - 1) < t))           //
        //    throw new std::runtime_error("Point out of time area.");                                                //
        //else while (t != _time_mesh->get_time_nodes()[time_index]) ++time_index;                                    //

        auto arr_r = _mesh2D->get_r_coordinates();
        auto arr_z = _mesh2D->get_z_coordinates();

        auto indexes_r = get_indexes(&arr_r, r);
        auto indexes_z = get_indexes(&arr_z, z);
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
        //fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
        std::cout << "Error at FEM2D::solve_elliptical. " + std::string(rterr.what());
    }
    catch (std::exception& ex) {
        //fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
        std::cout << "Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what());
    }
    //fl->write_pass_message("Written solution at: " + std::to_string(r) + " " + std::to_string(z) + " " + std::to_string(t));
    //delete fl;
    return ans;
}

double_t FEM2D::get_EMF_at(double_t r, double_t z, double_t t) {
    return double_t();
}

double_t FEM2D::get_B_at(double_t r, double_t z, double_t t) {
    return double_t();
}

double_t FEM2D::get_H_at(double_t r, double_t z, double_t t) {
    return double_t();
}

double_t FEM2D::get_sigma_at(double_t r, double_t z) {
    //FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    auto& elements = _mesh2D->get_local_elements_ref();
    auto arr_r = _mesh2D->get_r_coordinates_ptr();
    auto arr_z = _mesh2D->get_z_coordinates_ptr();
    try {
        if (r <= _mesh2D->get_points().begin()->r or (_mesh2D->get_points().end() - 1)->r <= r or
            z <= _mesh2D->get_points().begin()->z or (_mesh2D->get_points().end() - 1)->z <= z)
            throw new std::runtime_error("Point out of space area.");
        
        
        auto indexes_r = get_indexes(arr_r, r);
        auto indexes_z = get_indexes(arr_z, z);
        auto nr = _mesh2D->get_r_coordinates().size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;
        ans = elements[element_index].sigma;
    }
    catch (std::runtime_error& rterr) {
        //fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
        std::cout << "Error at FEM2D::solve_elliptical. " + std::string(rterr.what());
    }
    catch (std::exception& ex) {
        //fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
        std::cout << "Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what());
    }
    //fl->write_pass_message("Returned index at: " + std::to_string(r) + " " + std::to_string(z));
    //delete fl;
    return ans;
}
