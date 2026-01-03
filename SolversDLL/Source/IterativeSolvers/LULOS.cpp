#include "pch.h"
#include "../../Include/IterativeSolvers/LULOS.h"

void
LULOS::jacobi_preconditioning(SparseMatrix& A
                            , Vector& b
                            , const std::vector<double_t>& D) {
    for (size_t i(0); i < A.get_size(); ++i) {
        A.set_value(i, i, 1.0);
        b(i) = b(i) * D[i];
        for (size_t j(A.ig(i)); j < A.ig(i + 1); ++j) {
            A.set_value(i, A.jg(j), A(i, A.jg(j)) * (D[i] * D[A.jg(j)]));
            A.set_value(A.jg(j), i, A(A.jg(j), i) * (D[i] * D[A.jg(j)]));
        }
    }
}


void
LULOS::partitial_lu(SparseMatrix& A) {
    //throw std::exception("Not implemented");
    for (size_t i(0); i < A.get_size(); ++i) {
        for (size_t j(A.ig(i)); j < A.ig(i + 1); ++j) {
            auto jCol = A.jg(j);
            auto jk = A.ig(jCol);
            auto k = A.ig(i);
            auto sdvig = A.jg(A.ig(i)) - A.jg(A.ig(jCol));
            if (sdvig > 0) jk += sdvig;
            else k -= sdvig;
            double_t sumL = 0.0;
            double_t sumU = 0.0;
            for (; k < j && jk < A.ig(jCol + 1); k++, jk++) {
                sumL += A.al(k) * A.au(jk);
                sumU += A.au(k) * A.al(jk);
            }
            //        A._al[j] -= sumL;
            A.set_value(i, A.jg(j), A(i, A.jg(j)) - sumL);
            //        //A._al[j] /= A._di[jCol];
            A.set_value(i, A.jg(j), A(i, A.jg(j)) / A.di(jCol));
            //        A._au[j] -= sumU;
            A.set_value(A.jg(j), i, A(A.jg(j), i) - sumU);
            //        A._au[j] /= A._di[jCol];
            A.set_value(A.jg(j), i, A(A.jg(j), i) / A.di(jCol));
        }
        double_t sumD = 0.0;
        for (size_t j(A.ig(i)); j < A.ig(i + 1); ++j)
            sumD += A.al(j) * A.au(j);
        //A._di[i] -= sumD;
        A.set_value(i, i, A(i, i) - sumD);
    }
}


auto
LULOS::forward(const SparseMatrix& A
             , const Vector& b) -> Vector {
    Vector result; result.copy(b);
    for (size_t i(0); i < A.get_size(); ++i) {
        for (size_t j(A.ig(i)); j < A.ig(i + 1); ++j)
            result(i) -= A.al(j) * result(A.jg(j));
        result(i) /= A.di(i);
    } return result;
}

auto
LULOS::backward(const SparseMatrix& A
              , const Vector& b) -> Vector {
    Vector result; result.copy(b);
    for (int i(A.get_size() - 1); i >= 0; --i) { // >= !
        for (int j(A.ig(i + 1) - 1); j >= static_cast<int>(A.ig(i)); --j) // >= !
            result(A.jg(j)) -= A.au(j) * result(i);
    } return result;
}


auto
LULOS::solve(SparseMatrix& A
           , Vector& b) -> Vector {
    decltype(auto) clog = std::make_shared<ConsoleLogger>();
    Vector x(b.get_size()); Vector x_(b.get_size());

    std::vector<double_t> D{};
    for (size_t i(0); i < A.get_size(); ++i) D.push_back(1.0 / sqrt(A(i, i)));

    bool jacobi_precondited = true;
    if (jacobi_precondited) jacobi_preconditioning(A, b, D);

    SparseMatrix LU; LU.copy(A); partitial_lu(LU);

#ifdef _DEBUG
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
#endif

    Vector r = forward(LU, b - A * x);

    Vector r0; r0.copy(r);
    Vector z = backward(LU, r);
    Vector p = forward(LU, A * z);

    Vector tmp(b.get_size());

    Vector r_(b.get_size());
    Vector z_(b.get_size());
    Vector p_(b.get_size());
    decltype(auto) start_time = std::chrono::high_resolution_clock::now();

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
        //if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
    } while (iter < _max_iter && (r.norma() * r.norma()) / (r0.norma() * r0.norma()) >= _eps * _eps);
    decltype(auto) end_time = std::chrono::high_resolution_clock::now();
    decltype(auto) res = r.norma() / b.norma();
    decltype(auto) time_s = std::to_string(std::chrono::duration_cast<std::chrono::seconds>(end_time - start_time).count());
    clog->write_pass_message("LULOS computation finished.");
#ifdef _DEBUG
    clog->write_default_message("Total iterations : " + iter);
    clog->write_default_message("Residual : " + std::to_string(res));
    clog->write_default_message("Time spent (s): " + time_s);
#endif
    if (jacobi_precondited) for (size_t i(0); i < A.get_size(); ++i) x(i) = x(i) * D[i];
    return x;
}

auto
ISparseMatrixSolver::create_lulos() -> std::shared_ptr<ISparseMatrixSolver> {
    return std::make_shared<LULOS>();
}