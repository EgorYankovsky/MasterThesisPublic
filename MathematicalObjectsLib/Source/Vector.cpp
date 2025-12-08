#include "pch.h"
#include "../Include/Vector.h"

auto operator+(const Vector& v1, const Vector& v2) -> Vector {
	if (v1.get_size() != v2.get_size()) throw new std::exception("Vectors sizes aren't equal. Can't add them.");
	Vector ans(v1.get_size());
	for (size_t i(0); i < ans.get_size(); ++i) ans(i) = v1(i) + v2(i);
	return ans;
}
