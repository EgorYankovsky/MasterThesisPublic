#pragma once

#include <array>
#include <cmath>

#include "..\..\ParametersHeader.h"

class LocalMatrixM3D {
private:
    double_t _gamma;
    const size_t _size = 12;

    double_t _hx;
    double_t _hy;
    double_t _hz;

    std::array<std::array<double_t, 4>, 4> D = { {{4.0, 2.0, 2.0, 1.0},
                                                  {2.0, 4.0, 1.0, 2.0},
                                                  {2.0, 1.0, 4.0, 2.0},
                                                  {1.0, 2.0, 2.0, 4.0}} };    
public:
    LocalMatrixM3D(double_t g, double_t hx, double_t hy, double_t hz) : _gamma(g), _hx(hx), _hy(hy), _hz(hz) {}
    LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t kgamma);
    LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t kgamma);
    ~LocalMatrixM3D() {}
    double operator() (size_t i, size_t j) const;
    size_t get_size() const { return _size; };
};