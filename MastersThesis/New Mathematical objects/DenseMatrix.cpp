#include "DenseMatrix.h"

double_t DenseMatrix::get_value(size_t i, size_t j) const {
    if (i > _size || j > _size) throw std::invalid_argument("Index out of matrix size");
    return _values[i][j];
}

double_t& DenseMatrix::set_value(size_t i, size_t j) {
    if (i > _size || j > _size) throw std::invalid_argument("Index out of matrix size");
    return _values[i][j];
}

double_t DenseMatrix::operator()(size_t i, size_t j) const {
    return get_value(i, j);
}

double_t& DenseMatrix::operator()(size_t i, size_t j) {
    return set_value(i, j);
}