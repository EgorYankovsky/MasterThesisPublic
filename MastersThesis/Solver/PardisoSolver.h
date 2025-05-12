#pragma once

#include "stdafx.h"

#include "ISolver.h"

class PardisoSolver final : public ISolver {
public:
    PardisoSolver() {};
    PardisoSolver(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~PardisoSolver() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};