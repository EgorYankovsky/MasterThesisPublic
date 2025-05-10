#pragma once

#include <cmath>

class Functions {
public:
	~Functions() = delete;
	inline static double_t U(double_t r, double_t z, double_t t = 0.0) { return r + z; }
	inline static double_t F(double_t r, double_t z, double_t t = 0.0) { return z / (r * r);}
	inline static double_t BoundaryI(double_t r, double_t z, double_t t = 0.0) { return U(r, z, t); }
};
