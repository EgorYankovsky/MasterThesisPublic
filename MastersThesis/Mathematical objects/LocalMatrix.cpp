#include "LocalMatrix.h"

LocalMatrix::LocalMatrix(LocalElement local_element, std::vector<Point2D>& points, double_t lambda, double_t gamma, bool is_revert) {
    _lambda = lambda;
    _gamma = gamma;
    _rk0 = points[local_element.area[0]].r;
    _hr = points[local_element.area[1]].r - points[local_element.area[0]].r;
    _hz = points[local_element.area[2]].z - points[local_element.area[0]].z;
    _is_revert = is_revert;
    auto d = _rk0 / _hr;
    _mr1 = { { { (1.0 + d) * (1.0 + d), -1.0 * d * (1.0 + d) },
               {  -1.0 * d * (1.0 + d),                d * d }} };

    for (size_t i(0); i < 2; i++)
        for (size_t j(0); j < 2; j++)
        {
            _gr[i][j] = ((_rk0 + _hr / 2.0) / _hr) * _g[i][j];
            _mr[i][j] = (_hr / 6.0) * (_rk0 * _m1r[i][j] + (_hr / 2.0) * _m2r[i][j]);
            _mrr[i][j] = log(1.0 + 1.0 / d) * _mr1[i][j] - d * _g[i][j] + 0.5 * _mr2[i][j];
            _gz[i][j] = _g[i][j] / _hz;
            _mz[i][j] = (_hz / 6.0) * _mz[i][j];
        }
}

double_t LocalMatrix::operator()(size_t i, size_t j) const {
    if (i > 3 || j > 3) throw std::exception("Local matrix getter out of range");
    switch (_is_revert)
    {
    case true: return _lambda * (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]) +
                                                             _lambda * (_mrr[i % 2][j % 2] * _mz[i / 2][j / 2]);
    case false: return _gamma * (_mr[i % 2][j % 2] * _mz[i / 2][j / 2]);
    }
}
