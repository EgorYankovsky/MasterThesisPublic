#include "LocalMatrixM3D.h"

LocalMatrixM3D::LocalMatrixM3D(LocalElementVector local_element, std::vector<Rib>& ribs, const double_t kgamma) {
    _hx = ribs[local_element.area[0]].p2->x - ribs[local_element.area[0]].p1->x;
    _hy = ribs[local_element.area[4]].p2->y - ribs[local_element.area[4]].p1->y;
    _hz = ribs[local_element.area[8]].p2->z - ribs[local_element.area[8]].p1->z;
    _gamma = kgamma;
}

double LocalMatrixM3D::operator()(size_t i, size_t j) const {
    if (i / 3 == j / 3) return _gamma * _hx * _hy * _hz / 36.0 * D[i % 4][j % 4];
    return 0.0;
}