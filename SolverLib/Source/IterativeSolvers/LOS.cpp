#include "pch.h"
#include "../../Include/IterativeSolvers/LOS.h"

void
LOS::jacobi_preconditioning(GlobalMatrix& A, GlobalVector& b, const std::vector<double_t>& D) {
    //for (size_t i(0); i < A.get_size(); ++i) {
    //    A._di[i] = 1.0;
    //    //A._di[i] *= (D[i] * D[i]);
    //    b(i) *= D[i];
    //    for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j) {
    //        A._al[j] *= D[i] * D[A._jg[j]];
    //        A._au[j] *= D[i] * D[A._jg[j]];
    //    }
    //}
}

GlobalVector 
LOS::solve(GlobalMatrix A, GlobalVector b) {

    // D = diag(A) ^ (-0.5)
    /*std::vector<double_t> D{};
    for (auto matrix_diag_iter = A._di.begin(); matrix_diag_iter != A._di.end(); matrix_diag_iter++)
        D.push_back(1.0 / sqrt(*matrix_diag_iter));
    jacobi_preconditioning(A, b, D);

    GlobalVector x(b.get_size()); GlobalVector x_(b.get_size());
    GlobalVector r(b.get_size()); GlobalVector r_(b.get_size());
    GlobalVector z(b.get_size()); GlobalVector z_(b.get_size());
    GlobalVector p(b.get_size()); GlobalVector p_(b.get_size());

    double_t alph = 0.0; double_t beta = 0.0;

    r = b - A * x;

    z = r;
    p = A * r;
    auto start_time = std::chrono::high_resolution_clock::now();
    int iter = 0;
    do {
        x_ = x; z_ = z;
        r_ = r; p_ = p;

        alph = (p_ * r_) / (p_ * p_);

        x = x_ + alph * z_;
        r = r_ - alph * p_;

        beta = -1.0 * (p_ * (A * r)) / (p_ * p_);
        z = r + beta * z_;
        p = A * r + beta * p_;

        if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
        iter++;
    } while (iter < _max_iter && r.norma() / b.norma() >= _eps);
    auto end_time = std::chrono::high_resolution_clock::now();
    std::cout << "LOS computation finished.\nTotal iterations: " << iter << ".\nResidual: " << r.norma() / b.norma() << std::endl;
    std::cout << "Time spent (s): " << std::chrono::duration_cast<std::chrono::seconds>(end_time - start_time).count() << std::endl;
    
    for (size_t i(0); i < D.size(); ++i) x(i) = x(i) * D[i];
    return x;*/
    return GlobalVector();

}