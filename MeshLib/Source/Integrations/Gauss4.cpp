#include "pch.h"
#include "Include/Integrations/Gauss4.h"

auto
Gauss4::Integrate(const function& f) -> double_t {
    double_t ans(0.0);
    for (size_t k(0); k < 4; ++k)
        for (size_t j(0); j < 4; ++j)
            for (size_t i(0); i < 4; ++i)
                ans += _tau[k] * _tau[j] * _tau[i] * f(_t[k], _t[j], _t[i]);
    return ans;
}