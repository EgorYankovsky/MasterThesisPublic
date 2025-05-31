#pragma once

#include <array>
#include <vector>

#include "..\..\ParametersHeader.h"

class LocalMatrixM2D {
private:
    double_t _lambda;

    double_t _rk0 = 0.0;
    double_t _hr = 0.0;
    double_t _hz = 0.0;

    // Additional for Mr;
    std::array<std::array<double_t, 2>, 2> _m1r = { { {2.0, 1.0},
                                                      {1.0, 2.0} } };
    std::array<std::array<double_t, 2>, 2> _m2r = { { {1.0, 1.0},
                                                      {1.0, 3.0} } };

    std::array<std::array<double_t, 2>, 2> _mz = { { {2.0, 1.0},
                                                     {1.0, 2.0} } };

    std::array<std::array<double_t, 2>, 2> _mr{};
public:
    LocalMatrixM2D(LocalElement local_element, std::vector<Point2D>& points, const double_t klambda);
    ~LocalMatrixM2D() {}
    double_t operator() (size_t i, size_t j) const;
};