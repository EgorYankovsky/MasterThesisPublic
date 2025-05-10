#pragma once

#include "ISolver.h"

class LOS final : public ISolver {
public:
    LOS() {};
    LOS(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; };
    ~LOS() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};