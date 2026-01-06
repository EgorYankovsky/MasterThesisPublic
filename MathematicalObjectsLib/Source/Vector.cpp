#include "pch.h"
#include "Include/Vector.h"

auto 
Vector::create(const std::vector<double_t>& values) -> Vector {
	Vector v;
	v._values = values;
	return v;
}

auto 
operator+(const Vector& v1
		, const Vector& v2) -> Vector {
	if (v1.get_size() != v2.get_size()) throw new std::exception("Vectors sizes aren't equal. Can't add them.");
	Vector ans(v1.get_size());
	for (size_t i(0); i < ans.get_size(); ++i) ans(i) = v1(i) + v2(i);
	return ans;
}

auto 
operator-(const Vector& v1
		, const Vector& v2) -> Vector {
	if (v1.get_size() != v2.get_size()) throw new std::exception("Vectors sizes aren't equal. Can't substract them.");
	Vector ans(v1.get_size());
	for (size_t i(0); i < ans.get_size(); ++i) ans(i) = v1(i) - v2(i);
	return ans;
}

auto 
operator*(const Vector& v1
		, const Vector& v2) -> double_t {
	if (v1.get_size() != v2.get_size()) throw new std::exception("Vectors sizes aren't equal. Can't multiply them.");
	double_t ans(0.0);
	for (size_t i(0); i < v1.get_size(); ++i) ans += v1(i) * v2(i);
	return ans;
}

auto 
operator*(const double_t c
		, const Vector& v) -> Vector {
	Vector ans(v.get_size());
	for (size_t i(0); i < v.get_size(); ++i) ans(i) = c * v(i);
	return ans;
}

void 
operator<<(Vector& big_vector
		 , std::pair<const Vector&, const std::vector<size_t>&> kek) {
	for (size_t i(0); i < kek.second.size(); ++i)
		big_vector._values[kek.second[i]] += kek.first(i);
}

auto
Vector::norma() const -> double_t {
	double_t ans(0.0);
	for (size_t i(0); i < get_size(); ++i) ans += _values[i] * _values[i];
	return ans;
}