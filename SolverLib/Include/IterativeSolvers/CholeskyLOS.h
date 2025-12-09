#pragma once

#include "../ISolver.h"

class CholeskyCGM final : public ISolver {
private:
    void cholesky(SparseMatrix& A);
    auto move_for_cholesky(SparseMatrix& A, const Vector& vector) -> Vector;
    void partitial_decomposition(SparseMatrix &A);
    auto forward_iteration(SparseMatrix A, Vector b) -> Vector;
    auto backward_iteration(SparseMatrix A, Vector b) -> Vector;
public:
    CholeskyCGM() {};
    CholeskyCGM(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~CholeskyCGM() {};

    auto solve(SparseMatrix A, Vector b) -> Vector override;
};