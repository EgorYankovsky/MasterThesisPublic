#pragma once

#include "../ISolver.h"

class LULOS final : public ISolver {
private:
    void jacobi_preconditioning(GlobalMatrix& A, GlobalVector& b, const std::vector<double_t>& D);
    void partitial_lu(GlobalMatrix &A);
    GlobalVector forward(GlobalMatrix A, GlobalVector b);
    GlobalVector backward(GlobalMatrix A, GlobalVector b);
public:
    LULOS() {};
    LULOS(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~LULOS() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};