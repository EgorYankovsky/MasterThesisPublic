#include "LocalMatrixG3D.h"

LocalMatrixG3D::LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t klambda) {
    _hx = ribs[local_element.area[0]].p2->x - ribs[local_element.area[0]].p1->x;
    _hy = ribs[local_element.area[1]].p2->y - ribs[local_element.area[1]].p1->y;
    _hz = ribs[local_element.area[4]].p2->z - ribs[local_element.area[4]].p1->z;
    _lambda = klambda;
}

LocalMatrixG3D::LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t klambda) {
    _hx = points[ribs[local_element.area[0]].p2_index].x - points[ribs[local_element.area[0]].p1_index].x;
    _hy = points[ribs[local_element.area[1]].p2_index].y - points[ribs[local_element.area[1]].p1_index].y;
    _hz = points[ribs[local_element.area[4]].p2_index].z - points[ribs[local_element.area[4]].p1_index].z;
    _lambda = klambda;
}

double_t LocalMatrixG3D::operator()(size_t i, size_t j) const {
    if (i / 4 == 0 and j / 4 == 0) return _lambda * (_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hx * _hz) / (6.0 * _hy) * G2[i % 4][j % 4];
    if (i / 4 == 1 and j / 4 == 1) return _lambda * (_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4];
    if (i / 4 == 2 and j / 4 == 2) return _lambda * (_hx * _hz) / (6.0 * _hy) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4];
    if ((i / 4 == 1 and j / 4 == 0) or (i / 4 == 0 and j / 4 == 1)) return _lambda * -1.0 * _hz / 6.0 * G2[i % 4][j % 4];
    if ((i / 4 == 2 and j / 4 == 1) or (i / 4 == 1 and j / 4 == 2)) return _lambda * -1.0 * _hx / 6.0 * G1[i % 4][j % 4];
    if (i / 4 == 0 and j / 4 == 2) return _lambda * _hy / 6.0 * G3[i % 4][j % 4];
    if (i / 4 == 2 and j / 4 == 0) return _lambda * _hy / 6.0 * G3[j % 4][i % 4];
}