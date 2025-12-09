#include "pch.h"
#include "../../Include/IterativeSolvers/MCG.h"

void
MCG::jacobi_preconditioning(SparseMatrix& A, Vector& b, const std::vector<double_t>& D) {
    //for (size_t i(0); i < A.get_size(); ++i) {
    //    A._di[i] = 1.0;
    //    //A._di[i] *= (D[i] * D[i]);
    //    b(i) *= D[i];
    //    for (size_t j(A.ig(i)); j < A.ig(i + 1); ++j) {
    //        A._al[j] *= D[i] * D[A._jg[j]];
    //        A._au[j] *= D[i] * D[A._jg[j]];
    //    }
    //}
}

auto
MCG::solve(SparseMatrix A, Vector b) -> Vector {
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
    double_t alph = 0.0; double_t beta = 0.0;

    r = b - A * x;
    z = r;

    int32_t iter = 0;
    do {
        x_ = x; z_ = z; r_ = r;

        alph = (r_ * r_) / ((A * z_) * z_);

        x = x_ + alph * z_;
        r = r_ - alph * (A * z_);

        beta = (r * r) / (r_ * r_);
        z = r + beta * z_;

        iter++;
        if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
    } while (iter < _max_iter && r.norma() / b.norma() >= _eps);
    decltype(auto) res = r.norma() / b.norma();
    clog->write_pass_message("MCG computation finished.");
    clog->write_default_message("Total iterations : " + iter);
    clog->write_default_message("Residual : " + std::to_string(res));
    //for (size_t i(0); i < D.size(); ++i)
    //    x(i) = x(i) * D[i];
    return x;
}