#include "LocalMatrixG2D.h"

LocalMatrixG2D::LocalMatrixG2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda) {
    _lambda = 1.0 / klambda;
    _rk0 = points[local_element.area[0]].r;
    _hr = points[local_element.area[1]].r - points[local_element.area[0]].r;
    _hz = points[local_element.area[2]].z - points[local_element.area[0]].z;
    double_t d = _rk0 / _hr;
    
    for (size_t i(0); i < 2; i++)
        for (size_t j(0); j < 2; j++) {
            _gr[i][j] = ((_rk0 + _hr * 0.5) / _hr) * _g[i][j];
            _mr[i][j] = (_hr / 6.0) * (_rk0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
            _gz[i][j] = _g[i][j] / _hz;
            _mz[i][j] = (_hz / 6.0) * _mz[i][j];
        }
}

double_t LocalMatrixG2D::operator()(size_t i, size_t j) const {
    if (i > 3 || j > 3) throw std::exception("Local matrix getter out of range");
    return _lambda * (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]);
}