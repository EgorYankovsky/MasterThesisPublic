#include "FEM3D.h"

#include <filesystem>

const std::string FEM3D::_output_path = "Data\\Output\\AxisymmetricProblem\\";
/*
void FEM3D::solve_parabolic() {
    FileLogger* fl = new FileLogger();
    try {
        //solve_elliptical(_time_mesh->get_time_nodes()[0]);
        //auto local_elements = _mesh3D->get_local_elements();
        //auto points = _mesh3D->get_points();

        //GlobalVector zeros(_mesh3D->get_points().size()); for (auto& zero : zeros._values) zero = 0.0;
        //_solutions.push_back(zeros);

        // GMrr = G + Mrr
        //GlobalMatrix GMrr; GMrr.generate_portrait(&local_elements, _mesh3D->get_points().size());
        //GMrr.fill(&local_elements, &points, true);

        // Matrix of mass for time partition.
        //GlobalMatrix M; M.copy_portrait(GMrr); M.fill(&local_elements, &points, false);

        for (size_t i(1); i < _time_mesh->get_time_nodes().size(); ++i) {
            //GlobalMatrix A; A.copy(GMrr);
            GlobalVector b(_mesh3D->get_points().size());
            _time_scheme->apply(A, M, b, _mesh3D, _time_mesh, &_solutions, i);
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
}*/

void FEM3D::solve_elliptical(double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto local_elements = _mesh3D->get_local_elements();
        auto points = _mesh3D->get_points();
        GlobalMatrix A; A.generate_portrait(&local_elements, _mesh3D->get_points().size());
        GlobalVector b(_mesh3D->get_points().size());
        fl->write_default_message("Matrix and vector generated.");
        A.fill(&local_elements, &points, true); // A = G + Mrr
        b.fill(&local_elements, &points, time);
        fl->write_default_message("Matrix and vector filled values.");
        //for (size_t i(0); i < A.get_size(); ++i) {
        //    for (size_t j(0); j < A.get_size(); ++j) {
        //        if (A(i, j) == 0.0) std::cout << "     ";
        //        else std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
        //    }
        //    std::cout << "\t\t\t" << b(i) << std::endl;
        //}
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


/*
void FEM3D::solve_hyperbolic() {}


void FEM3D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    auto borders = _mesh3D->get_borders();
    auto points = _mesh3D->get_points();
    for (const auto& border : borders) {
        switch (border.border_type) {
        case 1:
            for (size_t j(m._ig[border.edge_points.first]); j < m._ig[border.edge_points.first + 1]; ++j) m._al[j] = 0.0;
            m._di[border.edge_points.first] = 1.0;
            for (size_t j(0); j < m._jg.size(); ++j) if (m._jg[j] == border.edge_points.first) m._au[j] = 0.0;
            for (size_t j(m._ig[border.edge_points.second]); j < m._ig[border.edge_points.second + 1]; ++j) m._al[j] = 0.0;
            m._di[border.edge_points.second] = 1.0;
            for (size_t j(0); j < m._jg.size(); ++j) if (m._jg[j] == border.edge_points.second) m._au[j] = 0.0;
            v._values[border.edge_points.first] = Functions::BoundaryI(points[border.edge_points.first].r,
                                                                       points[border.edge_points.first].z, 
                                                                       time);
            v._values[border.edge_points.second] = Functions::BoundaryI(points[border.edge_points.second].r,
                                                                        points[border.edge_points.second].z,
                                                                        time);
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

void FEM3D::solve() {
    switch (_equation_type) {
    case EquationType::Elliptical: solve_elliptical(); break;
    case EquationType::Parabolic:  solve_parabolic();  break;
    case EquationType::Hyperbolic: solve_hyperbolic(); break;
    default: break;
    }
}

/*
void FEM3D::write_answer() {
    std::cout << "Solutions amount: " << _solutions.size() << std::endl;
    for (size_t i(0); i < _solutions.size(); ++i) {
        std::cout << "Solution: " << i << std::endl;
        for (size_t j(0); j < _solutions[i].get_size(); ++j)
            std::cout << std::scientific << std::setprecision(15) << _solutions[i](j)<< std::endl;
    }
}
*/