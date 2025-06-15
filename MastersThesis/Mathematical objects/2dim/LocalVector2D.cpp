#include "LocalVector2D.h"

LocalVector2D::LocalVector2D(const LocalElement& local_element, const std::vector<Point2D>& points, double_t time) {
    _r0 = points[local_element.area[0]].r;
    _r1 = points[local_element.area[1]].r;
    _t = time;
    _z0 = points[local_element.area[0]].z;
    _z1 = points[local_element.area[2]].z;
    _hr = _r1 - _r0;
    _hz = _z1 - _z0;
    for (size_t i(0); i < 2; i++)
        for (size_t j(0); j < 2; j++) {
            _mr[i][j] = (_hr / 6.0) * (_r0 * _m1r[i][j] + (_hr / 2.0) * _m2r[i][j]);
            _mz[i][j] = (_hz / 6.0) * _mz[i][j];
        }
}

double_t LocalVector2D::operator()(size_t i) const {
    switch (i) {
    case 0:
        return _mr[0][0] * _mz[0][0] * Functions::F(_r0, _z0, _t) +
               _mr[0][1] * _mz[0][0] * Functions::F(_r1, _z0, _t) +
               _mr[0][0] * _mz[0][1] * Functions::F(_r0, _z1, _t) +
               _mr[0][1] * _mz[0][1] * Functions::F(_r1, _z1, _t);
    case 1:
        return _mr[1][0] * _mz[0][0] * Functions::F(_r0, _z0, _t) +
               _mr[1][1] * _mz[0][0] * Functions::F(_r1, _z0, _t) +
               _mr[1][0] * _mz[0][1] * Functions::F(_r0, _z1, _t) +
               _mr[1][1] * _mz[0][1] * Functions::F(_r1, _z1, _t);
    case 2:
        return _mr[0][0] * _mz[1][0] * Functions::F(_r0, _z0, _t) +
               _mr[0][1] * _mz[1][0] * Functions::F(_r1, _z0, _t) +
               _mr[0][0] * _mz[1][1] * Functions::F(_r0, _z1, _t) +
               _mr[0][1] * _mz[1][1] * Functions::F(_r1, _z1, _t);
    case 3:
        return _mr[1][0] * _mz[1][0] * Functions::F(_r0, _z0, _t) +
               _mr[1][1] * _mz[1][0] * Functions::F(_r1, _z0, _t) +
               _mr[1][0] * _mz[1][1] * Functions::F(_r0, _z1, _t) +
               _mr[1][1] * _mz[1][1] * Functions::F(_r1, _z1, _t);
    default:
        throw std::exception("Local vector out of range");
    }
}