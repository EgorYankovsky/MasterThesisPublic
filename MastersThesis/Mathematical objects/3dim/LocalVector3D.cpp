#include "LocalVector3D.h"

LocalVector3D::LocalVector3D(LocalElementVector local_element, std::vector<Rib>& ribs, double_t time) {
    _x0 = ribs[local_element.area[0]].p1->x;
    _x1 = ribs[local_element.area[0]].p2->x;
    _y0 = ribs[local_element.area[1]].p1->y;
    _y1 = ribs[local_element.area[1]].p2->y;    
    _z0 = ribs[local_element.area[4]].p1->z;
    _z1 = ribs[local_element.area[4]].p2->z;
    _t = time;
    _xm = 0.5 * (_x1 + _x0);
    _ym = 0.5 * (_y1 + _y0);
    _zm = 0.5 * (_z1 + _z0);
    M = new LocalMatrixM3D(local_element, ribs, 1.0);
}

double_t LocalVector3D::operator()(size_t i) const {
    auto scalar_mult = [](vector3D p1, vector3D p2) { return p1[0] * p2[0] + p1[1] * p2[1] + p1[2] * p2[2]; };
    std::array<double_t, 12> v = {
        scalar_mult(Functions::F(_xm, _y0, _z0, _t), vector3D{1.0, 0.0, 0.0}),
        scalar_mult(Functions::F(_xm, _y1, _z0, _t), vector3D{1.0, 0.0, 0.0}),
        scalar_mult(Functions::F(_xm, _y0, _z1, _t), vector3D{1.0, 0.0, 0.0}),
        scalar_mult(Functions::F(_xm, _y1, _z1, _t), vector3D{1.0, 0.0, 0.0}),
        
        scalar_mult(Functions::F(_x0, _ym, _z0, _t), vector3D{0.0, 1.0, 0.0}),
        scalar_mult(Functions::F(_x1, _ym, _z0, _t), vector3D{0.0, 1.0, 0.0}),
        scalar_mult(Functions::F(_x0, _ym, _z1, _t), vector3D{0.0, 1.0, 0.0}),
        scalar_mult(Functions::F(_x1, _ym, _z1, _t), vector3D{0.0, 1.0, 0.0}),

        scalar_mult(Functions::F(_x0, _y0, _zm, _t), vector3D{0.0, 0.0, 1.0}),
        scalar_mult(Functions::F(_x1, _y0, _zm, _t), vector3D{0.0, 0.0, 1.0}),
        scalar_mult(Functions::F(_x0, _y1, _zm, _t), vector3D{0.0, 0.0, 1.0}),
        scalar_mult(Functions::F(_x1, _y1, _zm, _t), vector3D{0.0, 0.0, 1.0}),
    };
    double_t ans = 0.0;
    for (uint8_t j(0); j < 12; ++j) ans += M->operator()(i, j) * v[j];
    return ans;
}
