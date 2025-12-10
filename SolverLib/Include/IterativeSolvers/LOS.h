#pragma once

#include "../ISolver.h"

class LOS final : public ISolver {
private:
    void jacobi_preconditioning(SparseMatrix&, Vector&, const std::vector<double_t>&);
public:
    LOS() {};
    LOS(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; };
    ~LOS() {};

    auto solve(SparseMatrix A, Vector b) -> Vector override;
};