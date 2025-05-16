#pragma once

#include "ITimeScheme.h"

class ExplicitScheme final : public ITimeScheme {
public:
    ExplicitScheme(int16_t time_basis) { this->_time_basis = time_basis; }
    ~ExplicitScheme() {};

    void apply(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& v) override;
};