#pragma once

#include <cmath>

class Functions {
public:
	~Functions() = delete;
	inline static double_t F(double_t r, double_t z, double_t t = 0.0) { return r + z + t;}
};
