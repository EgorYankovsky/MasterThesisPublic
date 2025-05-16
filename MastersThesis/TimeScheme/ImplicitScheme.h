#pragma once

#include "ITimeScheme.h"

class ImplicitScheme final : public ITimeScheme {

public:
    ImplicitScheme(int16_t time_basis) { this->_time_basis = time_basis; }
    ~ImplicitScheme() {};

    void apply(GlobalMatrix& A, GlobalMatrix& M, GlobalVector& b) override;
};