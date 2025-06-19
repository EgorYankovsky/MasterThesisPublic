#pragma once

#include <array>
#include <cmath>

#include "..\..\ParametersHeader.h"
#include "..\ILocalMatrix.h"

class LocalMatrixG3D final : public ILocalMatrix {
private:
    double_t _lambda;
    const size_t _ksize = 12;

    double_t _hx;
    double_t _hy;
    double_t _hz;

    std::array<std::array<double_t, 4>, 4> G1 = { {{ 2.0,  1.0, -2.0, -1.0},
                                                   { 1.0,  2.0, -1.0, -2.0},
                                                   {-2.0, -1.0,  2.0,  1.0},
                                                   {-1.0, -2.0,  1.0,  2.0}} };

    std::array<std::array<double_t, 4>, 4> G2 = { {{ 2.0, -2.0,  1.0, -1.0},
                                                   {-2.0,  2.0, -1.0,  1.0},
                                                   { 1.0, -1.0,  2.0, -2.0},
                                                   {-1.0,  1.0, -2.0,  2.0}} };

    std::array<std::array<double_t, 4>, 4> G3 = { {{-2.0,  2.0, -1.0,  1.0},
                                                   {-1.0,  1.0, -2.0,  2.0},
                                                   { 2.0, -2.0,  1.0, -1.0},
                                                   { 1.0, -1.0,  2.0, -2.0}} };
public:
    LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t klambda);
    LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t klambda);
    ~LocalMatrixG3D() {}
    double_t operator() (size_t i, size_t j) const override;
    inline size_t get_size() const override { return _ksize; };
};