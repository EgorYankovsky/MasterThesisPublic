#include "pch.h"
#include "../Include/DenseMatrix.h"

auto 
DenseMatrix::get_value(size_t i, size_t j) const -> double_t {
	if (i > _size || j > _size) throw std::invalid_argument("Index out of matrix size");
	return _values[i][j];
}

void 
DenseMatrix::set_value(size_t i, size_t j, double_t value) {
	if (i > _size || j > _size) throw std::invalid_argument("Index out of matrix size");
	_values[i][j] = value;
}

auto 
DenseMatrix::operator()(size_t i, size_t j) const -> double_t {
	if (i > _size || j > _size) throw std::invalid_argument("Index out of matrix size");
	return _values[i][j];
}

double_t& DenseMatrix::operator()(size_t i, size_t j) {
	if (i > _size || j > _size) throw std::invalid_argument("Index out of matrix size");
	return _values[i][j];
}

auto 
operator+(const DenseMatrix& M1, const DenseMatrix& M2) -> DenseMatrix {
	if (M1.get_size() != M2.get_size()) 
		throw new std::exception("Can't handle with dense matrices: their sizes aren't equal");
	DenseMatrix ans(M1.get_size());
	for (size_t i(0); i < ans.get_size(); ++i)
		for (size_t j(0); j < ans.get_size(); ++j)
			ans(i, j) = M1(i, j) + M2(i, j);
	return ans;
}

auto 
operator*(const DenseMatrix& M, const Vector& v) -> Vector {
	if (M.get_size() != v.get_size())
		throw new std::exception("Can't handle with mXv multiplication: their sizes aren't equal");
	Vector ans(v.get_size());
	for (size_t i(0); i < ans.get_size(); ++i)
		for (size_t j(0); j < ans.get_size(); ++j)
			ans(i) += M(i, j) * v(j);
	return ans;
}

auto 
operator-(const DenseMatrix& M1, const DenseMatrix& M2) -> DenseMatrix {
	if (M1.get_size() != M2.get_size())
		throw new std::exception("Can't handle with dense matrices: their sizes aren't equal");
	DenseMatrix ans(M1.get_size());
	for (size_t i(0); i < ans.get_size(); ++i)
		for (size_t j(0); j < ans.get_size(); ++j)
			ans(i, j) = M1(i, j) - M2(i, j);
	return ans;
}

auto 
operator*(const double_t c, const DenseMatrix& M) -> DenseMatrix {
	DenseMatrix ans(M.get_size());
	for (size_t i(0); i < ans.get_size(); ++i)
		for (size_t j(0); j < ans.get_size(); ++j)
			ans(i, j) = c * M(i, j);
	return ans;
}