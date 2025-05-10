#pragma once

#include <array>
#include <cmath>

#include "..\ParametersHeader.h"

class LocalMatrix {
private:
    double_t _lambda;
    double_t _gamma;
    const size_t _size = 4;

    double_t _rk0;
    double_t _hr;
    double_t _hz;

    bool _is_revert;
    
    std::array<std::array<double_t, 2>, 2> _g = { { { 1.0, -1.0},
                                                    {-1.0,  1.0} } };
    std::array<std::array<double_t, 2>, 2> _mz = { { {2.0, 1.0},
                                                     {1.0, 2.0} } };
    std::array<std::array<double_t, 2>, 2> _mr1;
    
    std::array<std::array<double_t, 2>, 2> _m1r = { { {2.0, 1.0},
                                                      {1.0, 2.0} } };
    std::array<std::array<double_t, 2>, 2> _m2r = { { {1.0, 1.0},
                                                      {1.0, 3.0} } };
    std::array<std::array<double_t, 2>, 2> _mr2 = { { {-3.0, 1.0},
                                                      { 1.0, 1.0} } };

    std::array<std::array<double_t, 2>, 2> _gr;
    std::array<std::array<double_t, 2>, 2> _mr;
    std::array<std::array<double_t, 2>, 2> _gz;
    std::array<std::array<double_t, 2>, 2> _mrr;


public:
    LocalMatrix(LocalElement local_element, std::vector<Point2D>& points, const double_t klambda, const double_t kgamma, bool is_revert = false);
    ~LocalMatrix() {}
    double operator() (size_t i, size_t j) const;
    size_t get_size() const { return _size; };
};