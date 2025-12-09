#pragma once

#include "../ISolver.h"

class LULOS final : public ISolver {
private:
    void jacobi_preconditioning(SparseMatrix& A, Vector& b, const std::vector<double_t>& D);
    void partitial_lu(SparseMatrix &A);
    Vector forward(SparseMatrix A, Vector b);
    Vector backward(SparseMatrix A, Vector b);
public:
    LULOS() {};
    LULOS(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~LULOS() {};

    Vector solve(SparseMatrix A, Vector b) override;
};