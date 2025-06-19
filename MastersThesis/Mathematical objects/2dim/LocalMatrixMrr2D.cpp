#include "LocalMatrixMrr2D.h"

LocalMatrixMrr2D::LocalMatrixMrr2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda) {
    _lambda = 1.0 / klambda;
    _rk0 = points[local_element.area[0]].r;
    _hr = points[local_element.area[1]].r - points[local_element.area[0]].r;
    _hz = points[local_element.area[2]].z - points[local_element.area[0]].z;
    double_t d = _rk0 / _hr;
    _mr1 = { { {(1 + d) * (1 + d), -d * (1 + d)},
               {     -d * (1 + d),        d * d} } };
    for (size_t i(0); i < 2; i++)
        for (size_t j(0); j < 2; j++) {
            auto a = log(1.0 + 1.0 / d);
            _mrr[i][j] = log(1.0 + 1.0 / d) * _mr1[i][j] - d * _g[i][j] + 0.5 * _mr2[i][j];
            _mz[i][j] = (_hz / 6.0) * _mz[i][j];
        }
}

double_t LocalMatrixMrr2D::operator()(size_t i, size_t j) const {
    if (i > 3 || j > 3) throw std::exception("Local matrix getter out of range");
    return _lambda * (_mrr[i % 2][j % 2] * _mz[i / 2][j / 2]);
}