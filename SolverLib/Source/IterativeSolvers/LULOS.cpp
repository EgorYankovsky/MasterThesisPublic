#include "pch.h"
#include "../../Include/IterativeSolvers/LULOS.h"

void 
LULOS::jacobi_preconditioning(SparseMatrix& A, Vector& b, const std::vector<double_t>& D) {
    throw std::exception("Can't handle with jacobi preconiting.");
    //for (size_t i(0); i < A.get_size(); ++i) {
    //    //A._di[i] = 1.0;
    //    A._di[i] *= (D[i] * D[i]);
    //    b(i) *= D[i];
    //    for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j) {
    //        A._al[j] *= D[i] * D[A._jg[j]];
    //        A._au[j] *= D[i] * D[A._jg[j]];
    //    }
    //}
}

void 
LULOS::partitial_lu(SparseMatrix& A) {
    throw std::exception("Not implemented");
    //for (size_t i(0); i < A.get_size(); ++i) {
    //    for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j) {
    //        auto jCol = A._jg[j];
    //        auto jk = A._ig[jCol];
    //        auto k = A._ig[i];
    //        auto sdvig = A._jg[A._ig[i]] - A._jg[A._ig[jCol]];
    //        if (sdvig > 0) jk += sdvig;
    //        else k -= sdvig;
    //        double_t sumL = 0.0;
    //        double_t sumU = 0.0;
    //        for (; k < j && jk < A._ig[jCol + 1]; k++, jk++) {
    //            sumL += A._al[k] * A._au[jk];
    //            sumU += A._au[k] * A._al[jk];
    //        }
    //        A._al[j] -= sumL;
    //        //A._al[j] /= A._di[jCol];
    //        A._au[j] -= sumU;
    //        A._au[j] /= A._di[jCol];
    //    }
    //    double_t sumD = 0.0;
    //    for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j)
    //        sumD += A._al[j] * A._au[j];
    //    A._di[i] -= sumD;
    //}
}

Vector 
LULOS::forward(SparseMatrix A, Vector b) {
    Vector result; result.copy(b);
    for (size_t i(0); i < A.get_size(); ++i) {
        for (size_t j(A.ig(i)); j < A.ig(i + 1); ++j)
            result(i) -= A.al(j) * result(A.jg(j));
        result(i) /= A.di(i);
    } return result;
}

Vector 
LULOS::backward(SparseMatrix A, Vector b) {
    Vector result; result.copy(b);
    for (int i(A.get_size() - 1); i >= 0; --i) { // >= !
        for (int j(A.ig(i + 1) - 1); j >= static_cast<int>(A.ig(i)); --j) // >= !
            result(A.jg(j)) -= A.au(j) * result(i);
    } return result;
}

Vector 
LULOS::solve(SparseMatrix A, Vector b) {
    auto clog = std::make_shared<ConsoleLogger>();
    clog->write_warning_message("Jacobi preconditing isn't implemented.");
    clog->write_warning_message("LU preconditing isn't implemented.");
    Vector x(b.get_size()); Vector x_(b.get_size());
    //
    //// D = diag(A) ^ (-0.5)
    //std::vector<double_t> D{};
    //for (auto matrix_diag_iter = A._di.begin(); matrix_diag_iter != A._di.end(); matrix_diag_iter++)
    //    D.push_back(1.0 / sqrt(*matrix_diag_iter));

    //jacobi_preconditioning(A, b, D);

    SparseMatrix LU; LU.copy(A); partitial_lu(LU);
    
    for (size_t i = 0; i < LU.get_size(); ++i) {
        if (std::abs(LU.di(i)) < 1e-10 or LU.di(i) < 0.0)
            std::cerr << "Small diagonal at i=" << i << ": " << LU.di(i) << std::endl;
    }
    size_t small_amount(0);
    for (size_t i(0); i < LU.get_size(); ++i)
        if (abs(LU.di(i)) < 1e-3) {
            std::cout << i << " " << LU.di(i) << std::endl;
            small_amount++;
        }
    std::cout << small_amount << std::endl;


    Vector r = forward(LU, b - A * x);

    Vector r0; r0.copy(r);
    Vector z = backward(LU, r);
    Vector p = forward(LU, A * z);
    
    Vector tmp(b.get_size());
    
    Vector r_(b.get_size());
    Vector z_(b.get_size());
    Vector p_(b.get_size());
    
    double_t alph = 0.0; double_t beta = 0.0;
    size_t iter = 0;
    do {
        x_ = x; z_ = z; r_ = r; p_ = p;
        alph = (p_ * r_) / (p_ * p_);
        x = x_ + alph * z_;
        r = r_ - alph * p_;
        tmp = forward(LU, A * backward(LU, r));
        beta = -1.0 * (p_ * tmp) / (p_ * p_);
        z = backward(LU, r) + beta * z_;
        p = tmp + beta * p_;
        iter++;
        if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
    } while (iter < _max_iter && (r.norma() * r.norma()) / (r0.norma() * r0.norma()) >= _eps * _eps);
    decltype(auto) res = r.norma() / b.norma();
    clog->write_pass_message("LULOS computation finished.");
    clog->write_default_message("Total iterations : " + iter);
    clog->write_default_message("Residual : " + std::to_string(res));
    
    //for (size_t i(0); i < D.size(); ++i) x(i) = x(i) * D[i];
    return x;
}