#pragma once

#include <array>
#include <vector>

#include "..\..\ParametersHeader.h"

class LocalMatrixMrr2D {
private:
    double_t _lambda;

    double_t _rk0 = 0.0;
    double_t _hr = 0.0;
    double_t _hz = 0.0;

    // Additional for Mrr.
    std::array<std::array<double_t, 2>, 2> _g = { { { 1.0, -1.0},
                                                    {-1.0,  1.0} } };
    std::array<std::array<double_t, 2>, 2> _mr1;
    std::array<std::array<double_t, 2>, 2> _mr2 = { { {-3.0, 1.0},
                                                      { 1.0, 1.0} } };


    std::array<std::array<double_t, 2>, 2> _mz = { { {2.0, 1.0},
                                                     {1.0, 2.0} } };
    
    std::array<std::array<double_t, 2>, 2> _mr{};
    std::array<std::array<double_t, 2>, 2> _mrr{};
public:
    LocalMatrixMrr2D(LocalElement local_element, std::vector<Point2D>& points, const double_t klambda);
    ~LocalMatrixMrr2D() {}
    double_t operator() (size_t i, size_t j) const;
};