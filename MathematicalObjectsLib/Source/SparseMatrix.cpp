#include "pch.h"
#include "../Include/SparseMatrix.h"

void 
SparseMatrix::generate_portrait(const std::vector<size_t>& elements, 
	const size_t& items_amount) {
	throw std::exception("Partrait generation must be declated as 1 function");
}

auto 
SparseMatrix::get_value(size_t i, size_t j) const -> double_t {
	if (i >= _size or j >= _size) throw std::exception("Index out of matrix size.");
	if (i == j) return _di[i];
	else if (i - j < 0) get_au_value(i, j);
	else if (i - j > 0) get_al_value(j, i);
}

auto 
SparseMatrix::get_al_value(size_t i, size_t j) const noexcept -> double_t {
	for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
		if (_jg[_ig[i] + ii] == j) return _al[_ig[i] + ii];
	return 0.0;
}

auto 
SparseMatrix::get_au_value(size_t i, size_t j) const noexcept -> double_t {
	for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
		if (_jg[_ig[i] + ii] == j) return _au[_ig[i] + ii];
	return 0.0;
}

double_t& 
SparseMatrix::set_value(size_t i, size_t j, double_t value) {
	throw std::exception("Not implemented.");
}

Vector 
operator*(const SparseMatrix& A, const Vector& b) {
	if (A.get_size() != b.get_size()) throw std::exception("Matrix and vector sizes aren't equal");
	Vector ans(b.get_size());
	for (size_t i(0); i < b.get_size(); ++i) {
		for (size_t j(0); j < A._ig[i + 1] - A._ig[i]; ++j) {
			ans(i) += A._al[A._ig[i] + j] * b(A._jg[A._ig[i] + j]);
			ans(A._jg[A._ig[i] + j]) += A._au[A._ig[i] + j] * b(i);
		}
		ans(i) += A._di[i] * b(i);
	} return ans;
}

SparseMatrix 
operator*(double_t c, const SparseMatrix& A) {
	SparseMatrix ans; ans.copy_portrait(A);
	for (size_t i(0); i < A._jg.size(); ++i) {
		ans._al[i] = c * A._al[i]; ans._au[i] = c * A._au[i];
	}
	for (size_t i(0); i < A._di.size(); ++i) ans._di[i] = c * A._di[i];
	return ans;
}

SparseMatrix 
operator+(const SparseMatrix& M1, const SparseMatrix& M2) {
	SparseMatrix ans; ans.copy_portrait(M1);
	for (size_t i = 0; i < M1._di.size(); ++i) ans._di[i] = M1._di[i] + M2._di[i];
	for (size_t i = 0; i < M1._al.size(); ++i) {
		ans._al[i] = M1._al[i] + M2._al[i]; ans._au[i] = M1._au[i] + M2._au[i];
	}
	return ans;
}

SparseMatrix 
operator-(const SparseMatrix& M1, const SparseMatrix& M2) {
	SparseMatrix ans; ans.copy_portrait(M1);
	for (size_t i = 0; i < M1._di.size(); ++i) ans._di[i] = M1._di[i] - M2._di[i];
	for (size_t i = 0; i < M1._al.size(); ++i) {
		ans._al[i] = M1._al[i] - M2._al[i]; ans._au[i] = M1._au[i] - M2._au[i];
	}
	return ans;
}