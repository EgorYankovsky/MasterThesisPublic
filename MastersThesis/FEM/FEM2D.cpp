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
        //for (size_t i(0); i < A.get_size(); ++i) {
        //    for (size_t j(0); j < A.get_size(); ++j) {
        //        std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
        //    }
        //    std::cout << "\t\t\t" << b(i) << std::endl;
        //}
        A.commit_boundary_conditions(&borders);
        b.commit_boundary_conditions(&borders, &points, 0.0);
        fl->write_default_message("Matrix and vector committed boundary conditions.");

        if (_solver == nullptr_t()) throw new std::runtime_error("Solver set as null pointer.");
        auto x = _solver->solve(A, b);
        
        //std::cout << std::endl;
        //std::cout << std::endl;
        //std::cout << std::endl;
        //std::cout << std::endl;

        //for (size_t i(0); i < A.get_size(); ++i) {
        //    for (size_t j(0); j < A.get_size(); ++j) {
        //        std::cout << std::fixed << std::setprecision(2) << abs(A(i, j)) << " ";
        //    }
        //    std::cout << "\t\t\t" << b(i) << std::endl;
        //}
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

void FEM2D::solve() {
    solve_elliptical();
}

void FEM2D::write_answer() {
}