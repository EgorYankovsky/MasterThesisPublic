#include "pch.h"
#include "Include/IterativeSolvers/CholeskyLOS.h"

void
CholeskyLOS::cholesky(SparseMatrix& A) {
    throw new std::exception("Cholesky preconditioner isn't implemented.");
    /*double suml = 0.0;
    double sumdi = 0.0;
    for (size_t i = 0; i < A.get_size(); i++) {
        size_t i0 = A._ig[i];
        size_t i1 = A._ig[i + 1];
        for (size_t k = i0; k < i1; k++) {
            size_t j = A._jg[k];
            size_t j0 = A._ig[j];
            size_t j1 = A._ig[j + 1];
            size_t ik = i0;
            size_t kj = j0;
            while (ik < k && kj < j1) {
                if (A._jg[ik] == A._jg[kj]) {
                    suml += A._al[ik] * A._al[kj];
                    ik++;
                    kj++;
                }
                else {
                    if (A._jg[ik] > A._jg[kj]) kj++;
                    else ik++;
                }
                A._al[k] = (A._al[k] - suml) / A._di[j];
                sumdi += A._al[k] * A._al[k];
                suml = 0.0;
            }
            A._di[i] = sqrt(A._di[i] - sumdi);
            sumdi = 0.0;
        }
    }*/
}

auto
CholeskyLOS::move_for_cholesky(SparseMatrix& A
                             , const Vector& vector) -> Vector {
    throw new std::exception("Cholesky preconditioner isn't implemented.");
    /*GlobalVector y(vector.get_size());
    GlobalVector x(vector.get_size()); y.copy(vector);
    double sum = 0.0;
    for (size_t i = 0; i < vector.get_size(); i++) {
        size_t i0 = A._ig[i];
        size_t i1 = A._ig[i + 1];
        for (size_t k = i0; k < i1; k++)
            sum += A._al[k] * y(A._jg[k]);
        y(i) = (y(i) - sum) / A._di[i];
        sum = 0.0;
    }
    x.copy(y);
    for (int i = static_cast<int>(A.get_size()) - 1; i >= 0; i--) {
        size_t i0 = A._ig[i];
        size_t i1 = A._ig[i + 1];
        x(i) = y(i) / A._di[i];
        for (size_t k = i0; k < i1; k++)
            y(A._jg[k]) -= A._al[k] * x(i);
    }
    return x;*/
    return Vector();
}

void 
CholeskyLOS::partitial_decomposition(SparseMatrix& A) {
    throw std::exception("CholeskyLOS::partitial_decomposition not implemented.");
}

auto 
CholeskyLOS::forward_iteration(SparseMatrix A, Vector b) -> Vector {
    throw std::exception("CholeskyLOS::forward_iteration not implemented.");
}

auto 
CholeskyLOS::backward_iteration(SparseMatrix A, Vector b) -> Vector {
    throw std::exception("CholeskyLOS::backward_iteration not implemented.");
}

auto
CholeskyLOS::solve(SparseMatrix& A
                 , Vector& b) -> Vector {
    throw std::exception("Not implemented.");
    auto clog = std::make_shared<ConsoleLogger>();
    clog->write_warning_message("Jacobi preconditing isn't implemented.");
    Vector x(b.get_size());

    size_t index;
    double alpha, beta;
    double tmp;
    Vector fstTemp(b.get_size());
    Vector sndTemp(b.get_size());
    cholesky(A);
    Vector r = b - A * x;
    Vector z = move_for_cholesky(A, r);
    for (index = 0; index < _max_iter && r.norma() / b.norma() >= _eps; index++) {
        tmp = move_for_cholesky(A, r) * r;
        sndTemp = A * z;
        alpha = tmp / (sndTemp * z);
        x = x + alpha * z;
        r = r - alpha * sndTemp;
        fstTemp = move_for_cholesky(A, r);
        beta = (fstTemp * r) / tmp;
        z = fstTemp + beta * z;
    }
    decltype(auto) res = r.norma() / b.norma();
    clog->write_pass_message("CholeskyLOS computation finished.");
    clog->write_default_message("Total iterations : " + std::to_string(index));
    clog->write_default_message("Residual : " + std::to_string(res));
    return x;
}