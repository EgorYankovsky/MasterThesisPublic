#pragma once

#include <cmath>

class Functions {
public:
	~Functions() = delete;
	inline static double_t U(double_t r, double_t z, double_t t = 0.0) { return t; }
	inline static double_t F(double_t r, double_t z, double_t t = 0.0) { return t / (r * r) + 1.0; }
	inline static double_t BoundaryI(double_t r, double_t z, double_t t = 0.0) { return U(r, z, t); }
};
