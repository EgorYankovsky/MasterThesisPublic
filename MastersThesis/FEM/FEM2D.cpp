#include "FEM2D.h"

#include <filesystem>


const std::string FEM2D::_output_path = "Data\\Output\\";

void FEM2D::solve_parabolic() {
}

void FEM2D::solve_elliptical() {
    FileLogger* fl = new FileLogger();
    try {
        auto local_elements = _mesh2D->get_local_elements();
        auto points = _mesh2D->get_points();
        auto borders = _mesh2D->get_borders();
        GlobalMatrix A; A.generate_portrait(&local_elements, _mesh2D->get_points().size());
        GlobalVector b(_mesh2D->get_points().size());
        fl->write_default_message("Matrix and vector generated.");
        A.fill(&local_elements, &points);
        b.fill(&local_elements, &points, 0.0);
        fl->write_default_message("Matrix and vector filled values.");
        for (size_t i(0); i < A.get_size(); ++i) {
            for (size_t j(0); j < A.get_size(); ++j) {
                if (A(i, j) == 0.0) std::cout << "     ";
                else std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
            }
            std::cout << "\t\t\t" << b(i) << std::endl;
        }
        A.commit_boundary_conditions(&borders);
        b.commit_boundary_conditions(&borders, &points, 0.0);
        for (size_t i(0); i < A.get_size(); ++i) {
            for (size_t j(0); j < A.get_size(); ++j) {
                if (A(i, j) == 0.0) std::cout << "     ";
                else std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
            }
            std::cout << "\t\t\t" << b(i) << std::endl;
        }
        fl->write_default_message("Matrix and vector committed boundary conditions.");
        symmetrize(A, b);
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        for (size_t i(0); i < A.get_size(); ++i) {
            for (size_t j(0); j < A.get_size(); ++j) {
                if (A(i, j) == 0.0) std::cout << "     ";
                else std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
            }
            std::cout << "\t\t\t" << b(i) << std::endl;
        }

        /*
        std::cout << "ig" << std::endl;
        for (auto values = A._ig.begin(); values != A._ig.end(); values++) std::cout << *values << " ";
        std::cout << std::endl;

        std::cout << "jg" << std::endl;
        for (auto values = A._jg.begin(); values != A._jg.end(); values++) std::cout << *values << " ";
        std::cout << std::endl;

        std::cout << "di" << std::endl;
        for (auto values = A._di.begin(); values != A._di.end(); values++) std::cout << *values << " ";
        std::cout << std::endl;

        std::cout << "al" << std::endl;
        for (auto values = A._al.begin(); values != A._al.end(); values++) std::cout << *values << " ";
        std::cout << std::endl;

        std::cout << "au" << std::endl;
        for (auto values = A._au.begin(); values != A._au.end(); values++) std::cout << *values << " ";
        std::cout << std::endl;
        */
        
        if (_solver == nullptr_t()) throw new std::runtime_error("Solver set as null pointer.");
        _solution = _solver->solve(A, b);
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

void FEM2D::symmetrize(GlobalMatrix& m, GlobalVector& v) {
    auto borders = _mesh2D->get_borders();
    for (const auto& border : borders) {
        if (border.border_type == 1) {
            for (size_t i(0); i < m._ig.size() - 1; ++i) {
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

                    //if (row == m._jg[m._ig[i] + j] and m._al[m._ig[i] + j] != 0) {
                    //    auto k = -v(row) * m._al[m._ig[i] + j];
                    //    v(i) += k;
                    //    m._al[m._ig[i] + j] = 0;
                    //}
                    //if (row == i and m._au[m._ig[i] + j] != 0) {
                    //    auto k = -v(row) * m._au[m._ig[i] + j];
                    //    v(m._jg[m._ig[i] + j]) += k;
                    //    m._au[m._ig[i] + j] = 0;
                    //}
                }
            }
        }
    }
}

void FEM2D::solve() {
    solve_elliptical();
}

void FEM2D::write_answer() {
    for (size_t i(0); i < _solution.get_size(); ++i)
        std::cout << std::scientific << std::setprecision(15) << _solution(i) << std::endl;
}