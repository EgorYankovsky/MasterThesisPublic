#include "FEM2D.h"

const std::string FEM2D::_output_path = "Data\\Output\\";

void FEM2D::solve_parabolic() {
}

void FEM2D::solve_elliptical() {
}

void FEM2D::solve() {
    A->generate_portrait(&_mesh2D->get_local_elements(), _mesh2D->get_points().size());
}

void FEM2D::write_answer() {
}
