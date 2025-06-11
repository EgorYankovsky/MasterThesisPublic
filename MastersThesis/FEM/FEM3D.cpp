#include "FEM3D.h"

#include <filesystem>

const std::string FEM3D::_output_path = "Data\\Output\\AxisymmetricProblem\\";

std::pair<size_t, size_t> get_indexes(std::vector<double_t>* points, double_t value) {
    std::pair<size_t, size_t> ans;
    if (points->empty()) return std::pair<size_t, size_t> {ULLONG_MAX, ULLONG_MAX};
    if (value == points->front()) return std::pair<size_t, size_t> {0, 1};
    if (value == points->back()) return std::pair<size_t, size_t> {points->size() - 1, points->size()};
    auto index = std::lower_bound(points->begin(), points->end(), value) - points->begin();
    return std::pair<size_t, size_t> {index - 1, index};
}

void FEM3D::solve_parabolic() {
    FileLogger* fl = new FileLogger();
    try {
        //solve_elliptical(_time_mesh->get_time_nodes()[0]);
        auto local_elements = _mesh3D->get_local_elements();
        auto points = _mesh3D->get_points();
        auto ribs = _mesh3D->get_ribs();
        
        // Solution of elliptical task at the beginning.
        GlobalVector zeros(_mesh3D->get_ribs().size());
        //_solutions.push_back(zeros);

        GlobalMatrix G; G.generate_portrait(&local_elements, _mesh3D->get_ribs().size());
        G.fillG(&local_elements, &ribs);
        GlobalMatrix M; M.copy_portrait(G); M.fillM(&local_elements, &ribs);

        for (size_t i(0); i < _time_mesh->get_time_nodes().size(); ++i) {
            GlobalMatrix A; A.copy(G);
            GlobalVector b(_mesh3D->get_ribs().size());
            //_time_scheme->apply(A, M, b, _mesh3D, _time_mesh, &_solutions, i);
            commit_boundary_condition(A, b, _time_mesh->get_time_nodes()[i]);
            auto x = _solver->solve(A, b);
            //_solutions.push_back(x);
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

void FEM3D::solve_elliptical(double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto local_elements = _mesh3D->get_local_elements();
        auto points = _mesh3D->get_points();
        auto ribs = _mesh3D->get_ribs();
        GlobalMatrix G; G.generate_portrait(&local_elements, _mesh3D->get_ribs().size());
        GlobalMatrix M; M.copy_portrait(G);
        GlobalVector b(_mesh3D->get_ribs().size());
        fl->write_default_message("Matrix and vector generated.");
        G.fillG(&local_elements, &ribs);
        M.fillM(&local_elements, &ribs);
        b.fill(&local_elements, &ribs, time);
        fl->write_default_message("Matrix and vector filled values.");
        //for (size_t i(0); i < A.get_size(); ++i) {
        //    for (size_t j(0); j < A.get_size(); ++j) {
        //        if (A(i, j) == 0.0) std::cout << "     ";
        //        else std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
        //    }
        //    std::cout << "\t\t\t" << b(i) << std::endl;
        //}
        GlobalMatrix A = G;// +M;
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

void FEM3D::solve_hyperbolic() {}

void FEM3D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    /*
    *  List<int> consideredBorder = [];
        foreach (var border in arrBrd) {
            switch (border[0]) {
                //  ” - I-„Ó Ó‰‡.
                case 1:
                for (int i = 2; i < 6; i++) {
                    if (consideredBorder.BinarySearch(border[i]) == 0) continue;
                    consideredBorder.Add(border[i]);
                    consideredBorder.Sort();
                    for (int j = m._ig[border[i]]; j < m._ig[border[i] + 1]; j++)
                        m._al[j] = 0.0D;
                    m._diag[border[i]] = 1.0D;
                    for (int j = border[i]; j < m._ig.Length - 1; j++) {
                        var row = m._jg[m._ig[j] .. m._ig[j + 1]];
                        if (row.BinarySearch(border[i]) < 0) continue;
                        for (int jj = 0; jj < row.Count; jj++)
                            if (row[jj] == border[i])
                                m._au[m._ig[j] + jj] = 0.0D;
                    }
                    v[border[i]] = 0.0D;
                }
                break;
                //  ” - II-„Ó Ó‰‡
                case 2:
                    for (int i = 2; i < 6; i++)
                        v[border[i]] += 0.0D;
                    break;
                //  ” - III-„Ó Ó‰‡
                case 3: throw new ArgumentException("œÓÍ‡ ÌÂÚ ‚ÓÁÏÓÊÌÓÒÚË Û˜ËÚ˚‚‡Ú¸  ” III-„Ó Ó‰‡");
            }
        }
    */
    
    auto borders = _mesh3D->get_borders();
    auto points = _mesh3D->get_points();
    auto ribs = _mesh3D->get_ribs();
    std::set<size_t> considered_borders{};

    for (const auto& border : borders) {
        switch (border.border_type) {
        case 1:
            for (auto rib_number : border.edges) {
                if (considered_borders.find(rib_number) == considered_borders.end()) {
                    considered_borders.emplace(rib_number);

                    for (size_t j(m._ig[rib_number]); j < m._ig[rib_number + 1]; ++j) m._al[j] = 0.0;
                    m._di[rib_number] = 1.0;
                    for (size_t j(0); j < m._jg.size(); ++j) if (m._jg[j] == rib_number) m._au[j] = 0.0;
                    
                    /*
                    for (size_t i(0); i < m._ig.size() - 1; ++i)
                        for (size_t j(0); j < m._ig[i + 1] - m._ig[i]; ++j) {
                            if ((rib_number == m._jg[m._ig[i] + j] or rib_number == m._jg[m._ig[i] + j]) and
                                m._al[m._ig[i] + j] != 0) {
                                auto k = -v(m._jg[m._ig[i] + j]) * m._al[m._ig[i] + j];
                                v(i) += k;
                                m._al[m._ig[i] + j] = 0;
                            }
                            if ((rib_number == i or rib_number == i) and m._au[m._ig[i] + j] != 0) {
                                auto k = -v(i) * m._au[m._ig[i] + j];
                                v(m._jg[m._ig[i] + j]) += k;
                                m._au[m._ig[i] + j] = 0;
                            }
                        }
                    */

                    /*
                    for (size_t j = m._ig[rib_number]; j < m._ig[rib_number + 1]; j++) m._al[j] = 0.0;
                    m._di[rib_number] = 1.0;
                    for (size_t j(rib_number); j < m._ig.size() - 1; j++) {
                        //auto row = m._jg[m._ig[j] ..m._ig[j + 1]];
                        std::vector<size_t> row{};
                        for (size_t ii(m._ig[j]); ii < m._ig[j + 1]; ++ii) row.push_back(m._jg[ii]);
                        if (std::find(row.begin(), row.end(), rib_number) == row.end()) continue;
                        //if (row.BinarySearch(rib_number) < 0) continue;
                        for (size_t jj(0); jj < row.size(); jj++)
                            if (row[jj] == rib_number)
                                m._au[m._ig[j] + jj] = 0.0;
                    }*/


                    /*
                    *  
                    foreach (var border in arrBrd)
                    {
                    switch (border[0])
                    {
                    case 1:
                    for (int i = 2; i < 6; i++)
                    {
                        for (int j = m._ig[border[i]]; j < m._ig[border[i] + 1]; j++)
                            m._al[j] = 0.0D;
                        m._diag[border[i]] = 1.0D;
                        for (int j = 0; j < m._jg.Count; j++)
                            if (m._jg[j] == border[i])
                                m._au[j] = 0.0D;
                    }

                    for (int i = 2; i < 6; i++)
                    {
                        var len = arrRibs[border[i]].Length;
                        var antinormal = ((arrRibs[border[i]].b.X - arrRibs[border[i]].a.X) / len,
                                          (arrRibs[border[i]].b.Y - arrRibs[border[i]].a.Y) / len,
                                          (arrRibs[border[i]].b.Z - arrRibs[border[i]].a.Z) / len);
                        var xm = 0.5D * (arrRibs[border[i]].b.X + arrRibs[border[i]].a.X);
                        var ym = 0.5D * (arrRibs[border[i]].b.Y + arrRibs[border[i]].a.Y);
                        var zm = 0.5D * (arrRibs[border[i]].b.Z + arrRibs[border[i]].a.Z);

                        var f = Function.A(xm, ym, zm, t);
                        var q = antinormal.Item1 * f.Item1 + antinormal.Item2 * f.Item2 + antinormal.Item3 * f.Item3;
                        v[border[i]] = q;
                    }
                    break;
                    // –ö–£ - II-–≥–æ —Ä–æ–¥–∞
                    case 2:
                        for (int i = 2; i < 4; i++)
                            v[border[i]] += 0.0D;
                        break;
                    // –ö–£ - III-–≥–æ —Ä–æ–¥–∞
                    case 3: throw new ArgumentException("–ü–æ–∫–∞ –Ω–µ—Ç –≤–æ–∑–º–æ–∂–Ω–æ—Å—Ç–∏ —É—á–∏—Ç—ã–≤–∞—Ç—å –ö–£ III-–≥–æ —Ä–æ–¥–∞");
                    */

                    auto vec_len = ribs[rib_number].get_length();
                    vector3D norm_vec{ (ribs[rib_number].p2->x - ribs[rib_number].p1->x) / vec_len,
                                       (ribs[rib_number].p2->y - ribs[rib_number].p1->y),
                                       (ribs[rib_number].p2->z - ribs[rib_number].p1->z) };
                    vector3D middle_vec{ 0.5 * (ribs[rib_number].p2->x + ribs[rib_number].p1->x),
                                         0.5 * (ribs[rib_number].p2->y + ribs[rib_number].p1->y),
                                         0.5 * (ribs[rib_number].p2->z + ribs[rib_number].p1->z) };
                    auto ans = Functions::BoundaryI(middle_vec[0], middle_vec[1], middle_vec[2], time);
                    v(rib_number) = ans[0] * norm_vec[0] + ans[1] * norm_vec[1] + ans[2] * norm_vec[2];
                }
            }
            /*
            for (int i = 2; i < 6; i++) {
                if (consideredBorder.BinarySearch(border[i]) == 0) continue;
                consideredBorder.Add(border[i]);
                consideredBorder.Sort();
                for (int j = m._ig[border[i]]; j < m._ig[border[i] + 1]; j++)
                    m._al[j] = 0.0D;
                m._diag[border[i]] = 1.0D;
                for (int j = border[i]; j < m._ig.Length - 1; j++) {
                    var row = m._jg[m._ig[j] ..m._ig[j + 1]];
                    if (row.BinarySearch(border[i]) < 0) continue;
                    for (int jj = 0; jj < row.Count; jj++)
                        if (row[jj] == border[i])
                            m._au[m._ig[j] + jj] = 0.0D;
                }
                v[border[i]] = 0.0D;
                */
            //}
            break;
        case 2:
        case 3:
        default:
            break;
        }
    }
}

void FEM3D::solve() {
    switch (_equation_type) {
    case EquationType::Elliptical: solve_elliptical(); break;
    case EquationType::Parabolic:  solve_parabolic();  break;
    case EquationType::Hyperbolic: solve_hyperbolic(); break;
    default: break;
    }
}

void FEM3D::write_answer() {
    std::cout << "Solutions amount: " << _solutions.size() << std::endl;
    //for (size_t i(0); i < _solutions.size(); ++i) {
    //    std::cout << "Solution: " << i << std::endl;
    //    for (size_t j(0); j < _solutions[i].get_size(); ++j)
    //        std::cout << std::scientific << std::setprecision(15) << _solutions[i](j)<< std::endl;
    //}
}

void FEM3D::write_test_output_at_every_time(double_t x, double_t y, double_t z) {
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

void FEM3D::add_solution(GlobalVector& q){
    _solutions.push_back(q);
}

void
FEM3D::calculate_intensity_of_electromagnetic_field() {
    auto _time = _time_mesh->get_time_nodes();
    //_A = _solutions;
    //GlobalVector zeros(_A[0].get_size());
    //_E.push_back(zeros);
    auto current_time_iter = _time.begin();
    for (size_t i(1); i < _solutions.size() - 1; ++i) {
        current_time_iter++;
        double_t delt_h_l(*current_time_iter - *(current_time_iter - 1));
        double_t delt_h_r(*(current_time_iter + 1) - *current_time_iter);
        //GlobalVector current_E(_solutions[i].get_size());
        //for (size_t j(0); j < _solutions[i].get_size(); ++j)
        //    current_E(j) = -1.0 * ((_A[i + 1](j) - _A[i - 1](j) / (delt_h_l + delt_h_r)));
        //_E.push_back(current_E);
    }
    double_t delt_h(*(current_time_iter + 1) - *current_time_iter);
    //GlobalVector last_E((*(_solutions.end() - 1)).get_size());
    //for (size_t j(0); j < (*(_solutions.end() - 1)).get_size(); ++j)
    //    last_E(j) = -1.0 * (((*(_A.end() - 1))(j) - (*(_A.end() - 2))(j) / delt_h));
    //_E.push_back(last_E);
}

vector3D FEM3D::get_soluton_at(double_t x, double_t y, double_t z, double_t t) {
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
        
        auto indexes_x = get_indexes(&_mesh3D->get_x_coordinates(), x);
        auto indexes_y = get_indexes(&_mesh3D->get_y_coordinates(), y);
        auto indexes_z = get_indexes(&_mesh3D->get_z_coordinates(), z);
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

vector3D FEM3D::get_A_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

vector3D FEM3D::get_E_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

vector3D FEM3D::get_EMF_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

vector3D FEM3D::get_B_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}

vector3D FEM3D::get_H_at(double_t x, double_t y, double_t z, double_t t) {
    return vector3D();
}