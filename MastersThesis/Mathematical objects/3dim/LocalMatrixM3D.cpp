#include "LocalMatrixM3D.h"

LocalMatrixM3D::LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t kgamma) {
    _hx = ribs[local_element.area[0]].p2->x - ribs[local_element.area[0]].p1->x;
    _hy = ribs[local_element.area[1]].p2->y - ribs[local_element.area[1]].p1->y;
    _hz = ribs[local_element.area[4]].p2->z - ribs[local_element.area[4]].p1->z;
    _gamma = kgamma;
}

LocalMatrixM3D::LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t kgamma) {
    _hx = points[ribs[local_element.area[0]].p2_index].x - points[ribs[local_element.area[0]].p1_index].x;
    _hy = points[ribs[local_element.area[1]].p2_index].y - points[ribs[local_element.area[1]].p1_index].y;
    _hz = points[ribs[local_element.area[4]].p2_index].z - points[ribs[local_element.area[4]].p1_index].z;
    _gamma = kgamma;
}

double_t LocalMatrixM3D::operator()(size_t i, size_t j) const {
    if (i / 4 == j / 4) return _gamma * _hx * _hy * _hz / 36.0 * D[i % 4][j % 4];
    return 0.0;
}