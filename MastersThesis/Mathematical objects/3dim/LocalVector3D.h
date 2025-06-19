#pragma once

#include <array>

#include "..\..\ParametersHeader.h"
#include "..\..\Functions\Functions.h"
//#include "..\..\Functions\EMFunctions.h"
#include "LocalMatrixM3D.h"
#include "..\ILocalVector.h"

//class DirectTask;

class LocalVector3D final : public ILocalVector {
private:
    const size_t _ksize = 12;
    double_t _x0; double_t _x1;
    double_t _y0; double_t _y1;
    double_t _z0; double_t _z1;
    double_t _xm; double_t _ym; double_t _zm;
    double_t _t;
    //LocalMatrixM3D* M = nullptr_t();
    std::array<double_t, 12> v;
    inline double_t scalar_mult(vector3D p1, vector3D p2) { return p1[0] * p2[0] + p1[1] * p2[1] + p1[2] * p2[2]; };
public:
    LocalVector3D() { /*M = new LocalMatrixM3D(1.0, 1.0, 1.0, 1.0);*/ }
    LocalVector3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, double_t time);
    LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D> &points,  const std::vector<Rib>& ribs, double_t time);
    LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D> &points,  const std::vector<Rib>& ribs, size_t index_t);
    ~LocalVector3D() {};
    inline double_t operator() (size_t i) const override { return v[i]; };
    inline double_t& operator() (size_t i) { return v[i]; };
    inline size_t get_size() const { return _ksize; }
};