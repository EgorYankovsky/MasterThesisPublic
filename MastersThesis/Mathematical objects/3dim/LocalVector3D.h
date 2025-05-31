#pragma once

#include <array>

#include "..\..\ParametersHeader.h"
#include "..\..\Functions\Functions.h"
#include "LocalMatrixM3D.h"

class LocalVector3D {
private:
    const size_t _size = 12;
    double_t _x0; double_t _x1;
    double_t _y0; double_t _y1;
    double_t _z0; double_t _z1;
    double_t _xm; double_t _ym; double_t _zm;
    double_t _t;
    LocalMatrixM3D* M = nullptr_t();
public:
    LocalVector3D(LocalElementVector local_element, std::vector<Rib>& ribs, double_t time);
    ~LocalVector3D() {};
    double_t operator() (size_t i) const;
    size_t get_size() const { return _size; }
};