#include "pch.h"
#include "Include/SparseMatrix.h"

void 
SparseMatrix::generate_portrait(const std::vector<std::vector<size_t>>& elements,
								const size_t& items_amount) {
	
	decltype(auto) item_amount_per_elem = elements[0].size();
	_ig.resize(items_amount + 1);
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
	_size = items_amount;
	_is_portrait_generated = true;
}

auto 
SparseMatrix::get_value(size_t i, size_t j) const -> double_t {
	if (i >= _size or j >= _size)  throw std::exception("Index out of matrix size.");
	if (i == j) return _di[i];
	else if (i < j) return get_au_value(j, i);
	else if (i > j) return get_al_value(i, j);
	throw std::exception("Wrong index parameters at SparseMatrix::get_value");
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

void 
SparseMatrix::set_al_value(size_t i, size_t j, double_t v) {
	for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
		if (_jg[_ig[i] + ii] == j) _al[_ig[i] + ii] = v;
}

void 
SparseMatrix::set_au_value(size_t i, size_t j, double_t v) {
	for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
		if (_jg[_ig[i] + ii] == j) _au[_ig[i] + ii] = v;
}

auto 
SparseMatrix::create(const std::vector<double_t>& al, 
						  const std::vector<double_t>& au, 
						  const std::vector<double_t>& di, 
						  const std::vector<size_t>& ig, 
						  const std::vector<size_t>& jg) -> SparseMatrix {
	SparseMatrix m(al, au, di, ig, jg);
	if (not m.check_portrait()) return SparseMatrix();
	return m;
}

void 
SparseMatrix::set_value(size_t i, size_t j, double_t value) {
	if (i >= _size or j >= _size) throw std::exception("Index out of matrix size.");
	if (i == j) _di[i] = value;
	else if (i < j) set_au_value(j, i, value);
	else if (i > j) set_al_value(i, j, value);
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

void 
operator<<(SparseMatrix& big_matrix, std::pair<const DenseMatrix&, const std::vector<size_t>&> kek) {
	decltype(auto) local_matrix = kek.first;
	decltype(auto) elems = kek.second;
	
	
	size_t ii(0);
	size_t n = local_matrix.get_size();
	for (const auto& i : elems) {
		size_t jj(0);
		for (const auto& j : elems) {
			size_t ind(0);
			double_t value = local_matrix(ii, jj);
			if (i == j) big_matrix._di[i] += value;
			else if (i < j) {
				ind = big_matrix._ig[j];
				for (; ind <= big_matrix._ig[j + 1] - 1; ind++) if (big_matrix._jg[ind] == i) break;
				big_matrix._au[ind] += value;
			}
			else if (i > j) {
				ind = big_matrix._ig[i];
				for (; ind <= big_matrix._ig[i + 1] - 1; ind++) if (big_matrix._jg[ind] == j) break;
				big_matrix._al[ind] += value;
			}
			++jj;
		}
		++ii;
	}
}