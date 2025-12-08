#pragma once

//#include "pch.h"

#include "Vector.h"

class DenseMatrix final {
private:
    size_t _size;
    std::vector<std::vector<double_t>> _values;
public:
    DenseMatrix() : _size(0), _values({}) {}
    DenseMatrix(size_t size) : _size(size) {
        _values.resize(_size);
        for (auto& row : _values)
            row.resize(_size);
    }
    ~DenseMatrix() {}

    inline auto get_size() const noexcept -> size_t { return _size; }

    auto get_value(size_t i, size_t j) const -> double_t;
    double_t& set_value(size_t i, size_t j);

    auto operator()(size_t i, size_t j) const -> double_t;
    double_t& operator()(size_t i, size_t j);

    friend auto operator+(const DenseMatrix&, const DenseMatrix&) -> DenseMatrix;
    friend auto operator*(const DenseMatrix&, const Vector&) -> Vector;
    friend auto operator-(const DenseMatrix&, const DenseMatrix&) -> DenseMatrix;
    friend auto operator*(const double_t, const DenseMatrix&) -> DenseMatrix;
};