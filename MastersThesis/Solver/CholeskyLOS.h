#pragma once

#include "ISolver.h"

class CholeskyLOS final : public ISolver {
private:
    void partitial_decomposition(GlobalMatrix &A);
    GlobalVector forward_iteration(GlobalMatrix A, GlobalVector b);
    GlobalVector backward_iteration(GlobalMatrix A, GlobalVector b);
public:
    CholeskyLOS() {};
    CholeskyLOS(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~CholeskyLOS() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};