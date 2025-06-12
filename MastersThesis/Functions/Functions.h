#pragma once

#include <cmath>

using vector3D = std::array<double_t, 3>;

class Functions {
public:
	~Functions() = delete;
	inline static double_t U(double_t r, double_t z, double_t t) { return t * t * t; }
	inline static double_t F(double_t r, double_t z, double_t t) { return (t * t * t) / (r * r) + 3.0 * t * t; }
	inline static double_t BoundaryI(double_t r, double_t z, double_t t) { return 0.0; }

	inline static vector3D A(double_t x, double_t y, double_t z, double_t t) { return vector3D{ t * t,
																								t * t,
																								t * t }; }

	inline static vector3D F(double_t x, double_t y, double_t z, double_t t) { return vector3D{ 2.0 * t,
																								2.0 * t,
																								2.0 * t }; }

	inline static vector3D BoundaryI(double_t x, double_t y, double_t z, double_t t) { return vector3D{ 0.0,
																										0.0,
																										0.0 };
	}
};