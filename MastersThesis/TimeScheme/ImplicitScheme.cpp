#include "ImplicitScheme.h"


void ImplicitScheme::basis_1(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // (1 / delt_t * M + G)q_j = b_j + 1 / delt_t * M * q_j_1
    auto local_elements = mesh->get_local_elements();
    auto points = mesh->get_points();
    double_t t_i = time_mesh->get_time_nodes()[time_iter];
    double_t t_i_1 = time_mesh->get_time_nodes()[time_iter - 1];
    double_t deltaT = t_i - t_i_1;
    GlobalMatrix A1; A1.copy(A);
    A = (1.0 / deltaT) * M + A1;
    GlobalVector b_i(mesh->get_points().size()); b_i.fill(&local_elements, &points, t_i);
    b = b_i + (1.0 / deltaT * M) * (*solutions)[time_iter - 1];
}

void ImplicitScheme::basis_2(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ImplicitScheme::basis_3(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ImplicitScheme::apply(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                           CylindricalMesh* mesh, TimeMesh* time_mesh, 
                           std::vector<GlobalVector>* solutions, size_t& time_iter) {
    switch (_time_basis) {
    case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    default: break;
    }
}
