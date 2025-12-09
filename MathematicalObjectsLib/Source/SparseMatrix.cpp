#include "pch.h"
#include "../Include/SparseMatrix.h"

void 
SparseMatrix::generate_portrait(const std::vector<std::vector<size_t>>& elements, 
								const size_t& items_amount) {
	
	_ig.resize(items_amount + 1);
	decltype(auto) item_amount_per_elem = elements[0].size();
	std::vector<std::vector<size_t>> additional_vector(items_amount);
	for (auto& element : elements)
		for (size_t i(0); i < item_amount_per_elem; ++i)
			for (size_t j(0); j < item_amount_per_elem; ++j) {
				bool is_not_contains = std::find(additional_vector[element[i]].begin(),
					additional_vector[element[i]].end(), element[j]) == additional_vector[element[i]].end();
				if (element[j] < element[i] and is_not_contains) {
					additional_vector[element[i]].push_back(element[j]);
					std::sort(additional_vector[element[i]].begin(), additional_vector[element[i]].end());
				}
			}
	_ig[0] = 0;
	for (size_t i(0); i < items_amount; i++) {
		_ig[i + 1] = _ig[i] + additional_vector[i].size();
		_jg.insert(_jg.end(), additional_vector[i].begin(), additional_vector[i].end());
	}
	_di.resize(items_amount);
	_al.resize(_jg.size());
	_au.resize(_jg.size());
	_is_portrait_generated = true;



	//_ig.resize(points_amount + 1);
	//std::vector<std::vector<size_t>> additional_vector(points_amount);
	//for (auto element = elements.begin(); element != elements.end(); element++)
	//	for (size_t i(0); i < 4; ++i)
	//		for (size_t j(0); j < 4; ++j)
	//			if (element->area[j] < element->area[i] and
	//				std::find(additional_vector[element->area[i]].begin(),
	//					additional_vector[element->area[i]].end(), element->area[j]) == additional_vector[element->area[i]].end()) {
	//				additional_vector[element->area[i]].push_back(element->area[j]);
	//				std::sort(additional_vector[element->area[i]].begin(), additional_vector[element->area[i]].end());
	//			}
	//_ig[0] = 0;
	//for (size_t i(0); i < points_amount; i++) {
	//	_ig[i + 1] = _ig[i] + additional_vector[i].size();
	//	_jg.insert(_jg.end(), additional_vector[i].begin(), additional_vector[i].end());
	//}
	//_di.resize(points_amount);
	//_al.resize(_jg.size());
	//_au.resize(_jg.size());
	//_is_portrait_generated = true;
	
	/*
	
	_ig.resize(ribs_amount + 1);
	std::vector<std::vector<size_t>> additional_vector(ribs_amount);
	for (auto element = elements.begin(); element != elements.end(); element++)
		for (size_t i(0); i < 12; ++i)
			for (size_t j(0); j < 12; ++j)
				if (element->area[j] < element->area[i] and
					std::find(additional_vector[element->area[i]].begin(),
						additional_vector[element->area[i]].end(), element->area[j]) == additional_vector[element->area[i]].end()) {
					additional_vector[element->area[i]].push_back(element->area[j]);
					std::sort(additional_vector[element->area[i]].begin(), additional_vector[element->area[i]].end());
				}
	_ig[0] = 0;
	for (size_t i(0); i < ribs_amount; i++) {
		_ig[i + 1] = _ig[i] + additional_vector[i].size();
		_jg.insert(_jg.end(), additional_vector[i].begin(), additional_vector[i].end());
	}
	_di.resize(ribs_amount);
	_al.resize(_jg.size());
	_au.resize(_jg.size());
	_is_portrait_generated = true;
	*/
	
	
	//throw std::exception("Partrait generation must be declated as 1 function");
}

auto 
SparseMatrix::get_value(size_t i, size_t j) const -> double_t {
	if (i >= _size or j >= _size) throw std::exception("Index out of matrix size.");
	if (i == j) return _di[i];
	else if (i < j) get_au_value(j, i);
	else if (i > j) get_al_value(i, j);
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

auto SparseMatrix::create(const std::vector<double_t>& al, 
						  const std::vector<double_t>& au, 
						  const std::vector<double_t>& di, 
						  const std::vector<size_t>& ig, 
						  const std::vector<size_t>& jg) -> SparseMatrix {
	SparseMatrix m(al, au, di, ig, jg);
	if (not m.check_portrait()) return SparseMatrix();
	return m;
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