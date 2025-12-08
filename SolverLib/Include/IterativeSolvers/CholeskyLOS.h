#pragma once

#include "../ISolver.h"

class CholeskyCGM final : public ISolver {
private:
    void cholesky(GlobalMatrix& A);
    GlobalVector move_for_cholesky(GlobalMatrix& A, const GlobalVector& vector);
    void partitial_decomposition(GlobalMatrix &A);
    GlobalVector forward_iteration(GlobalMatrix A, GlobalVector b);
    GlobalVector backward_iteration(GlobalMatrix A, GlobalVector b);
public:
    CholeskyCGM() {};
    CholeskyCGM(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~CholeskyCGM() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};