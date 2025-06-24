#include "Krank_Nicholson.h"

void Krank_NicholsonScheme::basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                                    CylindricalMesh* mesh, TimeMesh* time_mesh,
                                    std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // (1 / delt_t * M + 0.5 * (G + Ms3))q_j = 0.5 * (b_j + b_j_1) + (1 / delt_t * M - 0.5 * (G + Ms3)) q_j_1
    throw std::exception("Увы, мы не работаем");
    auto& local_elements = mesh->get_local_elements_ref();
    auto& points = mesh->get_points_ref();
    auto& time = time_mesh->get_time_nodes_ref();
    auto& q_1 = solutions->back();
    double_t t_i = time[time_iter];
    double_t t_i_1 = time[time_iter - 1];
    double_t deltaT = t_i - t_i_1;
    GlobalMatrix A1; A1.copy(A);
    A = (1.0 / deltaT) * M + (0.5 * A);
    GlobalVector b_i_1(points.size()); //b_i_1.fill(local_elements, points, t_i_1);
    GlobalVector b_i(points.size()); //b_i.fill(local_elements, points, t_i);
    b = 0.5 * (b_i + b_i_1) + (1.0 / deltaT * M - 0.5 * A1) * q_1;
}

void Krank_NicholsonScheme::basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                                    CylindricalMesh* mesh, TimeMesh* time_mesh,
                                    std::vector<GlobalVector>* solutions, size_t& time_iter) {
    throw std::exception("Увы, мы не работаем");
    // Написать коэффициенты красиво здесь.
    if (time_iter == 0) {
        auto solution0 = solutions->begin(); 
        solutions->push_back(*solution0);
        time_iter++;
    }

}

void Krank_NicholsonScheme::basis_3(GlobalMatrix& A, const const GlobalMatrix& M, GlobalVector& b,
                                    CylindricalMesh* mesh, TimeMesh* time_mesh,
                                    std::vector<GlobalVector>* solutions, size_t& time_iter) {
    throw std::exception("Увы, мы не работаем");
    // Тема, ну посчитай коэффициенты, пожалуйста. :`-(
    if (time_iter == 0) {
        auto solution0 = solutions->begin();
        solutions->push_back(*solution0);
        solutions->push_back(*solution0);
        time_iter += 2;
    }
}

void Krank_NicholsonScheme::basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, CartesianMesh* mesh, 
                                    TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter) {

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
    double_t deltT = t_i - t_i_1;
    GlobalMatrix A1; A1.copy(A);
    A = (1 / deltT) * M + 0.5 * A1;
    GlobalVector b_i(ribs_r.size()); //b_i.fill(local_elements_r, ribs_r, t_i);
    GlobalVector b_i_1(ribs_r.size()); //b_i_1.fill(local_elements_r, ribs_r, t_i_1);
    b = 0.5 * (b_i + b_i_1) + 1.0 / deltT * M * q_1 - 0.5 * A1 * q_1;
}

void Krank_NicholsonScheme::basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, CartesianMesh* mesh, 
                                    TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter) {
    auto& local_elements_r = mesh->get_local_elements_ref();
    auto& points_r = mesh->get_points_ref();
    auto& ribs_r = mesh->get_ribs_ref();
    auto& time_r = time_mesh->get_time_nodes_ref();
    while (solutions->size() < 2) {
        apply_initial_conditions(solutions, mesh, time_r[time_iter]);
        ++time_iter;
    }
    auto& q_1 = solutions->back();
    auto& q_2 = *(solutions->end() - 2);

    double_t t_i = time_r[time_iter];
    double_t t_i_1 = time_r[time_iter - 1];
    double_t t_i_2 = time_r[time_iter - 2];

    double_t deltT = t_i - t_i_2;

    GlobalMatrix A1; A1.copy(A);
    A = (1 / (deltT * deltT) + 1 / (2 * deltT)) * M + 0.5 * A1;
    GlobalVector b_i(ribs_r.size()); //b_i.fill(local_elements_r, ribs_r, t_i);
    GlobalVector b_i_1(ribs_r.size()); //b_i_1.fill(local_elements_r, ribs_r, t_i_2);

    b = 0.5 * (b_i + b_i_1) + (1.0 / (2 * deltT) - 1 / (deltT * deltT)) * M * q_2 - 0.5 * A1 * q_2 + 2 / (deltT * deltT) * M * q_1;
}

void Krank_NicholsonScheme::basis_3(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, CartesianMesh* mesh, 
                                    TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter) {
}


void Krank_NicholsonScheme::apply_initial_conditions(std::vector<GlobalVector>* solutions, CartesianMesh* mesh, double_t current_time) {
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

void Krank_NicholsonScheme::apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                                  CylindricalMesh* mesh, TimeMesh* time_mesh,
                                  std::vector<GlobalVector>* solutions, size_t& time_iter) {
    switch (_time_basis) {
        case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        default: break;
    }
}

void Krank_NicholsonScheme::apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, CartesianMesh* mesh, 
                                  TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter) {
    switch (_time_basis) {
    case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    default: break;
    }
}