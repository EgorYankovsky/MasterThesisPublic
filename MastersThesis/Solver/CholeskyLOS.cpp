#include "CholeskyLOS.h"

void CholeskyLOS::partitial_decomposition(GlobalMatrix& A) {
    for (size_t i(0); i < A.get_size(); ++i) {
        for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j) {
            auto jCol = A._jg[j];
            auto jk = A._ig[jCol];
            auto k = A._ig[i];
            auto sdvig = A._jg[A._ig[i]] - A._jg[A._ig[jCol]];
            if (sdvig > 0) jk += sdvig;
            else k -= sdvig;
            double_t sumL = 0.0;
            double_t sumU = 0.0;
            for (; k < j && jk < A._ig[jCol + 1]; k++, jk++) {
                sumL += A._al[k] * A._au[jk];
                sumU += A._au[k] * A._al[jk];
            }
            A._al[j] -= sumL; A._al[j] /= A._di[jCol];
            A._au[j] -= sumU; A._au[j] /= A._di[jCol];
        }
        double_t sumD = 0.0;
        for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j)
            sumD += A._al[j] * A._au[j];
        A._di[i] = sqrt(A._di[i] - sumD);
    }
}

GlobalVector CholeskyLOS::forward_iteration(GlobalMatrix A, GlobalVector b) {
    GlobalVector result; result.copy(b);
    for (size_t i(0); i < A.get_size(); ++i) {
        for (size_t j(A._ig[i]); j < A._ig[i + 1]; ++j)
            result(i) -= A._al[j] * result(A._jg[j]);
        result(i) /= A._di[i];
    }
    return result;
}

GlobalVector CholeskyLOS::backward_iteration(GlobalMatrix A, GlobalVector b) {
    GlobalVector result; result.copy(b);
    for (int i(A.get_size() - 1); i > 0; --i) { // >= !
        // std::cout << i << std::endl;
        for (int j(A._ig[i + 1] - 1); j > A._ig[i]; --j) // >= !
            result(A._jg[j]) -= A._au[j] * result(i);
    }
    return result;
}

GlobalVector CholeskyLOS::solve(GlobalMatrix A, GlobalVector b) {
    GlobalVector x(b.get_size()); GlobalVector x_(b.get_size());
    
    GlobalMatrix SQ; SQ.copy(A); partitial_decomposition(SQ);
    GlobalVector r = forward_iteration(SQ, b - A * x);
    GlobalVector r0; r0.copy(r);
    GlobalVector z = backward_iteration(SQ, r);
    GlobalVector p = forward_iteration(SQ, A * z);
    
    GlobalVector tmp(b.get_size());
    
    GlobalVector r_(b.get_size());
    GlobalVector z_(b.get_size());
    GlobalVector p_(b.get_size());
    
    double_t alph = 0.0; double_t beta = 0.0;
    size_t iter = 0;
    do {
        x_ = x; z_ = z; r_ = r; p_ = p;
        alph = (p_ * r_) / (p_ * p_);
        x = x_ + alph * z_;
        r = r_ - alph * p_;
        tmp = forward_iteration(SQ, A * backward_iteration(SQ, r));
        beta = -1.0 * (p_ * tmp) / (p_ * p_);
        z = backward_iteration(SQ, r) + beta * z_;
        p = tmp + beta * p_;
        iter++;
        if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
    } while (iter < _max_iter && (r.norma() * r.norma()) / (r0.norma() * r0.norma()) >= _eps * _eps);
    std::cout << "CholeskyLOS computation finished.\nTotal iterations: " << iter << ".\nResidual: " << r.norma() / b.norma() << std::endl;
    return x;
}