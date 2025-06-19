#pragma once

#include <array>

#include "..\..\ParametersHeader.h"
#include "..\..\Functions\Functions.h"
#include "..\ILocalVector.h"

class LocalVector2D final : public ILocalVector {
private:
    const size_t _ksize = 4;
    
    double_t _r0;
    double_t _r1;
    double_t _z0;
    double_t _z1;
    double_t _hr;
    double_t _hz;
    double_t _t;

    std::array<std::array<double_t, 2>, 2> _m2r = {{{1.0, 1.0},
                                                    {1.0, 3.0}}};
    std::array<std::array<double_t, 2>, 2> _mz =  {{{2.0, 1.0},
                                                    {1.0, 2.0}}};
    std::array<std::array<double_t, 2>, 2> _m1r = {{{2.0, 1.0},
                                                    {1.0, 2.0}}};
    std::array<std::array<double_t, 2>, 2> _mr;

public:
    LocalVector2D(const LocalElement& local_element, const std::vector<Point2D>& points, double_t time);
    ~LocalVector2D() {};

    double_t operator() (size_t i) const override;
    inline size_t get_size() const override { return _ksize; }
};