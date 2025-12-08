#include "pch.h"
#include "../../Include/IterativeSolvers/LULOS.h"

void 
LULOS::jacobi_preconditioning(GlobalMatrix& A, GlobalVector& b, const std::vector<double_t>& D) {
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
LULOS::partitial_lu(GlobalMatrix& A) {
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

GlobalVector 
LULOS::forward(GlobalMatrix A, GlobalVector b) {
    //GlobalVector result; result.copy(b);
    //for (size_t i(0); i < A.get_size(); ++i) {
    //    for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j)
    //        result(i) -= A._al[j] * result(A._jg[j]);
    //    result(i) /= A._di[i];
    //}
    //return result;
    return GlobalVector();

}

GlobalVector 
LULOS::backward(GlobalMatrix A, GlobalVector b) {
    //GlobalVector result; result.copy(b);
    //for (int i(A.get_size() - 1); i >= 0; --i) { // >= !
    //    for (int j(A._ig[i + 1] - 1); j >= static_cast<int>(A._ig[i]); --j) // >= !
    //        result(A._jg[j]) -= A._au[j] * result(i);
    //}
    //return result;
    return GlobalVector();

}

GlobalVector 
LULOS::solve(GlobalMatrix A, GlobalVector b) {
    //GlobalVector x(b.get_size()); GlobalVector x_(b.get_size());
    //
    //// D = diag(A) ^ (-0.5)
    //std::vector<double_t> D{};
    //for (auto matrix_diag_iter = A._di.begin(); matrix_diag_iter != A._di.end(); matrix_diag_iter++)
    //    D.push_back(1.0 / sqrt(*matrix_diag_iter));

    //jacobi_preconditioning(A, b, D);

    //GlobalMatrix LU; LU.copy(A); partitial_lu(LU);
    
    //for (size_t i = 0; i < LU._di.size(); ++i) {
    //    if (std::abs(LU._di[i]) < 1e-10 or LU._di[i] < 0.0)
    //        std::cerr << "Small diagonal at i=" << i << ": " << LU._di[i] << std::endl;
    //}
    //size_t small_amount(0);
    //for (size_t i(0); i < LU._di.size(); ++i)
    //    if (abs(LU._di[i]) < 1e-3) {
    //        std::cout << i << " " << LU._di[i] << std::endl;
    //        small_amount++;
    //    }
    //std::cout << small_amount << std::endl;


    //GlobalVector r = forward(LU, b - A * x);

    //GlobalVector r0; r0.copy(r);
    //GlobalVector z = backward(LU, r);
    //GlobalVector p = forward(LU, A * z);
    //
    //GlobalVector tmp(b.get_size());
    //
    //GlobalVector r_(b.get_size());
    //GlobalVector z_(b.get_size());
    //GlobalVector p_(b.get_size());
    //
    //double_t alph = 0.0; double_t beta = 0.0;
    //size_t iter = 0;
    //do {
    //    x_ = x; z_ = z; r_ = r; p_ = p;
    //    alph = (p_ * r_) / (p_ * p_);
    //    x = x_ + alph * z_;
    //    r = r_ - alph * p_;
    //    tmp = forward(LU, A * backward(LU, r));
    //    beta = -1.0 * (p_ * tmp) / (p_ * p_);
    //    z = backward(LU, r) + beta * z_;
    //    p = tmp + beta * p_;
    //    iter++;
    //    if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
    //} while (iter < _max_iter && (r.norma() * r.norma()) / (r0.norma() * r0.norma()) >= _eps * _eps);
    //std::cout << "LULOS computation finished.\nTotal iterations: " << iter << ".\nResidual: " << r.norma() / b.norma() << std::endl;
    //for (size_t i(0); i < D.size(); ++i) x(i) = x(i) * D[i];
    //return x;
    return GlobalVector();

}