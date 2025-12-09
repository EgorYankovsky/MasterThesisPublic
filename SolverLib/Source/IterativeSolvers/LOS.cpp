#include "pch.h"
#include "../../Include/IterativeSolvers/LOS.h"

void
LOS::jacobi_preconditioning(SparseMatrix& A, Vector& b, const std::vector<double_t>& D) {
    throw std::exception("Can't handle with jacobi preconiting.");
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

auto 
LOS::solve(SparseMatrix A, Vector b) -> Vector {
    auto clog = std::make_shared<ConsoleLogger>();
    clog->write_warning_message("Jacobi preconditing isn't implemented.");
    // D = diag(A) ^ (-0.5)
    //std::vector<double_t> D{};
    //for (auto matrix_diag_iter = A._di.begin(); matrix_diag_iter != A._di.end(); matrix_diag_iter++)
    //    D.push_back(1.0 / sqrt(*matrix_diag_iter));
    //jacobi_preconditioning(A, b, D);

    Vector x(b.get_size()); Vector x_(b.get_size());
    Vector r(b.get_size()); Vector r_(b.get_size());
    Vector z(b.get_size()); Vector z_(b.get_size());
    Vector p(b.get_size()); Vector p_(b.get_size());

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
    
    decltype(auto) res = r.norma() / b.norma();
    clog->write_pass_message("LOS computation finished.");
    clog->write_default_message("Total iterations : " + iter);
    clog->write_default_message("Residual : " + std::to_string(res));
    auto time_s = std::to_string(std::chrono::duration_cast<std::chrono::seconds>(end_time - start_time).count());
    clog->write_default_message("Time spent (s): " + time_s);
    //for (size_t i(0); i < D.size(); ++i) x(i) = x(i) * D[i];
    return x;
}