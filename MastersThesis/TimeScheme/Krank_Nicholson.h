#pragma once

#include "ITimeScheme.h"

class Krank_NicholsonScheme final : public ITimeScheme {
public:
    Krank_NicholsonScheme() {}
    ~Krank_NicholsonScheme() {};

    void apply(GlobalMatrix& m, GlobalVector& v) override;
};