#include "FEM2D.h"

const std::string FEM2D::_output_path = "Data\\Output\\";

void FEM2D::solve_parabolic() {
}

void FEM2D::solve_elliptical() {
    FileLogger* fl = new FileLogger();
    try {
        auto local_elements = _mesh2D->get_local_elements();
        auto points = _mesh2D->get_points();
        GlobalMatrix A; A.generate_portrait(&local_elements, _mesh2D->get_points().size());
        GlobalVector b(_mesh2D->get_points().size());
        fl->write_default_message("Matrix and vector generated.");
        A.fill(&local_elements, &points);
        //b.fill();
        fl->write_default_message("Matrix and vector generated.");

    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. ");
    }
}

void FEM2D::solve() {
    solve_elliptical();
}

void FEM2D::write_answer() {
}