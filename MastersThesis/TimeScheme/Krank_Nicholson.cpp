#include "Krank_Nicholson.h"

/*void Krank_NicholsonScheme::basis_1(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& v)
{
    double t = time[layer];
    double t1 = time[layer - 1];

    double deltaT = t - t1;

    A = (1.0 / deltaT) * M + (0.5 * A);

    v = v
    
    double[] temp = new double[B.Length];

    

    // Правая часть
    LocalToGlobal(globalMatrix, t, 3); // b^{j}
    LocalToGlobal(globalMatrix, t1, 3); // b^{j-1}

    for (int i = 0; i < B.Length; i++)
        B[i] /= 2.0;

    temp = MMatrix.MatrixByVectorMultiplication(q[layer - 1]);
    for (int i = 0; i < B.Length; i++)
        B[i] += 1.0 / (deltaT)*temp[i];

    temp = GMatrix.MatrixByVectorMultiplication(q[layer - 1]);
    for (int i = 0; i < B.Length; i++)
        B[i] -= 1.0 / 2.0 * temp[i];
}*/

void Krank_NicholsonScheme::basis_1(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
                                    CylindricalMesh* mesh, TimeMesh* time_mesh,
                                    std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // (1 / delt_t * M + 0.5 * (G + Ms3))q_j = 0.5 * (b_j + b_j_1) + (1 / delt_t * M - 0.5 * (G + Ms3)) q_j_1
    auto local_elements = mesh->get_local_elements();
    auto points = mesh->get_points();
    double_t t_i = time_mesh->get_time_nodes()[time_iter];
    double_t t_i_1 = time_mesh->get_time_nodes()[time_iter - 1];
    double_t deltaT = t_i - t_i_1;
    GlobalMatrix A1; A1.copy(A);
    A = (1.0 / deltaT) * M + (0.5 * A);
    GlobalVector b_i_1(mesh->get_points().size()); b_i_1.fill(&local_elements, &points, t_i_1);
    GlobalVector b_i(mesh->get_points().size()); b_i.fill(&local_elements, &points, t_i);
    b = 0.5 * (b_i + b_i_1) + (1.0 / deltaT * M - 0.5 * A1) * (*solutions)[time_iter - 1];
}

void Krank_NicholsonScheme::basis_2(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
                                    CylindricalMesh* mesh, TimeMesh* time_mesh,
                                    std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // Написать коэффициенты красиво здесь.
    if (time_iter == 0) {
        auto solution0 = solutions->begin(); 
        solutions->push_back(*solution0);
        time_iter++;
    }

}

void Krank_NicholsonScheme::basis_3(GlobalMatrix& A, const GlobalMatrix M, GlobalVector& b,
                                    CylindricalMesh* mesh, TimeMesh* time_mesh,
                                    std::vector<GlobalVector>* solutions, size_t& time_iter) {
    // Тема, ну посчитай коэффициенты, пожалуйста. :`-(
    if (time_iter == 0) {
        auto solution0 = solutions->begin();
        solutions->push_back(*solution0);
        solutions->push_back(*solution0);
        time_iter += 2;
    }
}

void Krank_NicholsonScheme::basis_1(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
    CartesianMesh* mesh, TimeMesh* time_mesh,
    std::vector<GlobalVector>* solutions, size_t& time_iter) {

    if (solutions->size() == 0) {
        apply_initial_conditions(solutions, mesh, time_mesh->get_time_nodes()[time_iter]);
        ++time_iter;
    }
    auto local_elements = mesh->get_local_elements();
    auto points = mesh->get_points();
    auto ribs = mesh->get_ribs();
    double_t t_i = time_mesh->get_time_nodes()[time_iter];
    double_t t_i_1 = time_mesh->get_time_nodes()[time_iter - 1];

    double_t deltT = t_i - t_i_1;

    GlobalMatrix A1; A1.copy(A);
    A = (1 / deltT) * M + 0.5 * A1;
    GlobalVector b_i(mesh->get_ribs().size()); b_i.fill(&local_elements, &ribs, t_i);
    GlobalVector b_i_1(mesh->get_ribs().size()); b_i_1.fill(&local_elements, &ribs, t_i_1);

    b = 0.5 * (b_i + b_i_1) + 1.0 / deltT * M * (*solutions)[time_iter - 1] - 0.5 * A1 * (*solutions)[time_iter - 1];
}

void Krank_NicholsonScheme::basis_2(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, CartesianMesh* mesh, TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter)
{
    while (solutions->size() < 2) {
        apply_initial_conditions(solutions, mesh, time_mesh->get_time_nodes()[time_iter]);
        ++time_iter;
    }
    auto local_elements = mesh->get_local_elements();
    auto points = mesh->get_points();
    auto ribs = mesh->get_ribs();
    double_t t_i = time_mesh->get_time_nodes()[time_iter];
    double_t t_i_1 = time_mesh->get_time_nodes()[time_iter - 1];
    double_t t_i_2 = time_mesh->get_time_nodes()[time_iter - 2];

    double_t deltT = t_i - t_i_2;

    GlobalMatrix A1; A1.copy(A);
    A = (1 / (deltT * deltT) + 1 / (2 * deltT)) * M + 0.5 * A1;
    GlobalVector b_i(mesh->get_ribs().size()); b_i.fill(&local_elements, &ribs, t_i);
    GlobalVector b_i_1(mesh->get_ribs().size()); b_i_1.fill(&local_elements, &ribs, t_i_2);

    b = 0.5 * (b_i + b_i_1) + (1.0 / (2 * deltT) - 1 / (deltT * deltT)) * M * (*solutions)[time_iter - 2] - 0.5 * A1 * (*solutions)[time_iter - 2] + 2 / (deltT * deltT) * M * (*solutions)[time_iter - 1];
}

void Krank_NicholsonScheme::basis_3(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, CartesianMesh* mesh, TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter)
{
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

/*void Krank_NicholsonScheme::basis_2(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& v)
{
    double t = time[layer];
    double t1 = time[layer - 1];
    double t2 = time[layer - 2];

    double deltaT = t - t1;

    double[] temp = new double[B.Length];

    globalMatrix.CopyMatrix(MMatrix);
    globalMatrix.MultiplicationByCoefficient(1 / (deltaT * deltaT) + 1 / (2 * deltaT)); // Левая часть
    GMatrix.MultiplicationByCoefficient(1.0 / 2.0);
    globalMatrix.Sum_Matrix(GMatrix); // Левая часть
    GMatrix.MultiplicationByCoefficient(2.0);

    // Правая часть
    LocalToGlobal(globalMatrix, t, 3);
    LocalToGlobal(globalMatrix, t2, 3);

    for (int i = 0; i < B.Length; i++)
        B[i] /= 2.0;

    temp = MMatrix.MatrixByVectorMultiplication(q[layer - 2]);
    for (int i = 0; i < B.Length; i++)
        B[i] += (1 / (2 * deltaT) - 1 / (deltaT * deltaT)) * temp[i];

    temp = GMatrix.MatrixByVectorMultiplication(q[layer - 2]);
    for (int i = 0; i < B.Length; i++)
        B[i] -= 1.0 / 2.0 * temp[i];

    temp = MMatrix.MatrixByVectorMultiplication(q[layer - 1]);
    for (int i = 0; i < B.Length; i++)
        B[i] += 2.0 / (deltaT * deltaT) * temp[i];
}*/

void Krank_NicholsonScheme::apply(GlobalMatrix& A, const GlobalMatrix M, GlobalVector& b,
                                  CylindricalMesh* mesh, TimeMesh* time_mesh,
                                  std::vector<GlobalVector>* solutions, size_t& time_iter) {
    switch (_time_basis) {
        case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
        default: break;
    }
}

void Krank_NicholsonScheme::apply(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, CartesianMesh* mesh, TimeMesh* time_mesh, std::vector<GlobalVector>* solutions, size_t& time_iter)
{
    switch (_time_basis) {
    case 1: basis_1(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    case 2: basis_2(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    case 3: basis_3(A, M, b, mesh, time_mesh, solutions, time_iter); break;
    default: break;
    }
}