#include "ImplicitScheme.h"


void ImplicitScheme::basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // (1 / delt_t * M + G)q_j = b_j + 1 / delt_t * M * q_j_1
    auto& local_elements_r = mesh->get_local_elements_ref();
    auto& points_r = mesh->get_points_ref();
    auto& time_r = time_mesh->get_time_nodes_ref();
    if (solutions->size() == 0) {
        apply_initial_conditions(solutions, mesh, time_mesh->get_time_nodes()[time_iter]);
        ++time_iter;
    }
    auto& q_1 = solutions->back();
    double_t t_i = time_r[time_iter];
    double_t t_i_1 = time_r[time_iter - 1];
    double_t deltaT = t_i - t_i_1;
    GlobalMatrix A1; A1.copy(A);
    A = (1.0 / deltaT) * M + A1;
    GlobalVector b_i(mesh->get_points().size()); b_i.fill(local_elements_r, points_r, t_i, 10.0, 0.0);
    b = b_i + (1.0 / deltaT) * (M * q_1);
}

void ImplicitScheme::basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
    auto& local_elements_r = mesh->get_local_elements_ref();
    auto& points_r = mesh->get_points_ref();
    auto& time_r = time_mesh->get_time_nodes_ref();
    while (solutions->size() < 2) {
        //apply_initial_conditions(solutions, mesh, time_mesh->get_time_nodes()[time_iter]);
        solutions->push_back(solutions->at(0));
        ++time_iter;
    }
    auto& q_1 = solutions->back();
    auto& q_2 = *(solutions->end() - 2);
    double_t t_i = time_r[time_iter];
    double_t t_i_1 = time_r[time_iter - 1];
    double_t t_i_2 = time_r[time_iter - 2];

    double_t deltT = t_i - t_i_2;
    double_t deltT0 = t_i - t_i_1;
    double_t deltT1 = t_i_1 - t_i_2;

    GlobalMatrix A1; A1.copy(A);

    A = (deltT + deltT0) / (deltT * deltT0) * M + A1;
    GlobalVector b_i(mesh->get_points().size()); b_i.fill(local_elements_r, points_r, t_i, 10.0, 0.0);
    b = b_i - deltT0 / (deltT * deltT1) * M * q_2 + deltT / (deltT1 * deltT0) * M * q_1;
}

void ImplicitScheme::basis_3(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
    while (solutions->size() < 3) {
        //apply_initial_conditions(solutions, mesh, time_mesh->get_time_nodes()[time_iter]);
        solutions->push_back(solutions->at(0));
        ++time_iter;
    }
    auto local_elements = mesh->get_local_elements();
    auto points = mesh->get_points();
    double_t t_i = time_mesh->get_time_nodes()[time_iter];
    double_t t_i_1 = time_mesh->get_time_nodes()[time_iter - 1];
    double_t t_i_2 = time_mesh->get_time_nodes()[time_iter - 2];
    double_t t_i_3 = time_mesh->get_time_nodes()[time_iter - 3];

    double_t deltT01 = t_i - t_i_1;
    double_t deltT02 = t_i - t_i_2;
    double_t deltT03 = t_i - t_i_3;
    double_t deltT12 = t_i_1 - t_i_2;
    double_t deltT13 = t_i_1 - t_i_3;
    double_t deltT23 = t_i_2 - t_i_3;

    GlobalMatrix A1; A1.copy(A);
    A = (1 / deltT03 + 1 / deltT02 + 1 / deltT01) * M + A1;
    GlobalVector b_i(mesh->get_points().size()); b_i.fill(local_elements, points, t_i, 10.0, 0.0);
    b = b_i + deltT02 * deltT01 / (deltT23 * deltT13 * deltT03) * M * (*solutions)[time_iter - 3] - deltT03 * deltT01 / (deltT23 * deltT12 * deltT02) * M * (*solutions)[time_iter - 2] + deltT03 * deltT02 / (deltT13 * deltT12 * deltT01) * M * (*solutions)[time_iter - 1];
}

void ImplicitScheme::basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,  CartesianMesh* mesh, 
                             TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // (1 / delt_t * M + G)q_j = b_j + 1 / delt_t * M * q_j_1
    auto& local_elements_r = mesh->get_local_elements_ref();
    auto& points_r = mesh->get_points_ref();
    auto& ribs_r = mesh->get_ribs_ref();
    auto& time_r = time_mesh->get_time_nodes_ref();
    if (solutions->size() == 0) {
        apply_initial_conditions(solutions, mesh, time_r[time_iter]);
        ++time_iter;
    }
    auto& q_1 = solutions->back();
    double_t t_i = time_r[time_iter];
    double_t t_i_1 = time_r[time_iter - 1];
    double_t deltaT = t_i - t_i_1;
    GlobalMatrix A1; A1.copy(A);
    A = (1.0 / deltaT) * M + A1;
    GlobalVector b_i(ribs_r.size()); b_i.fill(local_elements_r, ribs_r, t_i);
    b = b_i + (1.0 / deltaT * M) * q_1;
}

void ImplicitScheme::basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, CartesianMesh* mesh, 
                             TimeMesh* time_mesh,  std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // ((deltT + deltT0) / (deltT * deltT0) * M + G)q_j = b_j - deltT0 / (deltT * deltT1) * M * q_j_2 + deltT / (deltT1 * deltT0) * M * q_j_1
    auto& local_elements_r = mesh->get_local_elements_ref();
    auto& points_r = mesh->get_points_ref();
    auto& ribs_r = mesh->get_ribs_ref();
    auto& time_r = time_mesh->get_time_nodes_ref();
    while (solutions->size() < 2) {
        //apply_initial_conditions(solutions, mesh, time_r[time_iter]);
        solutions->push_back(solutions->at(0));
        ++time_iter;
    }
    auto& q_1 = solutions->back();
    auto& q_2 = *(solutions->end() - 2);
    double_t t_i = time_r[time_iter];
    double_t t_i_1 = time_r[time_iter - 1];
    double_t t_i_2 = time_r[time_iter - 2];
    double_t deltT = t_i - t_i_2;
    double_t deltT0 = t_i - t_i_1;
    double_t deltT1 = t_i_1 - t_i_2;
    GlobalMatrix A1; A1.copy(A);
    A = (deltT + deltT0) / (deltT * deltT0) * M + A1;
    GlobalVector b_i(ribs_r.size()); b_i.fill(local_elements_r, ribs_r, t_i);
    b = b_i - deltT0 / (deltT * deltT1) * M * q_2 + deltT / (deltT1 * deltT0) * M * q_1;
}

void ImplicitScheme::basis_3(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, CartesianMesh* mesh, 
                             TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter) {
    auto& local_elements_r = mesh->get_local_elements_ref();
    auto& points_r = mesh->get_points_ref();
    auto& ribs_r = mesh->get_ribs_ref();
    auto& time_r = time_mesh->get_time_nodes_ref();
    while (solutions->size() < 3) {
        //apply_initial_conditions(solutions, mesh, time_r[time_iter]);
        solutions->push_back(solutions->at(0));
        ++time_iter;
    }
    auto& q_1 = solutions->back();
    auto& q_2 = *(solutions->end() - 2);
    auto& q_3 = *(solutions->end() - 3);
    double_t t_i = time_r[time_iter];
    double_t t_i_1 = time_r[time_iter - 1];
    double_t t_i_2 = time_r[time_iter - 2];
    double_t t_i_3 = time_r[time_iter - 3];

    double_t deltT01 = t_i - t_i_1;
    double_t deltT02 = t_i - t_i_2;
    double_t deltT03 = t_i - t_i_3;
    double_t deltT12 = t_i_1 - t_i_2;
    double_t deltT13 = t_i_1 - t_i_3;
    double_t deltT23 = t_i_2 - t_i_3;


    GlobalMatrix A1; A1.copy(A);
    A = (1 / deltT03 + 1/ deltT02 + 1 / deltT01) * M + A1;
    GlobalVector b_i(ribs_r.size()); b_i.copy(b);
    b = b_i + deltT02 * deltT01 / (deltT23 * deltT13 * deltT03) * M * q_3 - deltT03 * deltT01 / (deltT23 * deltT12 * deltT02) * M * q_2 + deltT03 * deltT02 / (deltT13 * deltT12 * deltT01) * M * q_1;
}

void ImplicitScheme::apply_initial_conditions(std::vector<GlobalVector>* solutions, 
                                              CylindricalMesh* mesh, double_t current_time) {
    auto points = mesh->get_points();
    GlobalVector v(points.size());
    for (size_t i(0); i < points.size(); ++i)
        v(i) = Functions::U(points[i].r, points[i].z, current_time);
    solutions->push_back(v);
}

void ImplicitScheme::apply_initial_conditions(std::vector<GlobalVector>* solutions, 
                                              CartesianMesh* mesh, double_t current_time) {
    auto ribs = mesh->get_ribs();
    GlobalVector v(ribs.size());
    for (size_t i(0); i < ribs.size(); ++i) {
        auto vec_i_len = ribs[i].get_length();
        vector3D vec = { (ribs[i].p2->x - ribs[i].p1->x) / vec_i_len,
                         (ribs[i].p2->y - ribs[i].p1->y) / vec_i_len,
                         (ribs[i].p2->z - ribs[i].p1->z) / vec_i_len };
        vector3D vector_mid = { 0.5 * (ribs[i].p2->x + ribs[i].p1->x),
                                0.5 * (ribs[i].p2->y + ribs[i].p1->y),
                                0.5 * (ribs[i].p2->z + ribs[i].p1->z) };
        auto ans = Functions::A(vector_mid[0], vector_mid[1], vector_mid[2], current_time);
        v(i) = ans[0] * vec[0] + ans[1] * vec[1] + ans[2] * vec[2];
    }
    solutions->push_back(v);
}

void ImplicitScheme::apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, 
                           CylindricalMesh* mesh, TimeMesh* time_mesh, 
                           std::vector<GlobalVector>* solutions, size_t& time_iter) {
    switch (_time_basis) {
        case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        default: break;
    }
}

void ImplicitScheme::apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, 
                           CartesianMesh* mesh, TimeMesh* time_mesh, 
                           std::vector<GlobalVector>* solutions, size_t& time_iter) {
    switch (_time_basis) {
        case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        default: break;
    }
}