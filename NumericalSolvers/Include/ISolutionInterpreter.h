#pragma once

#include <cmath>

using vector3D = std::array<double_t, 3>;

class ISolutionInterpreter {
public:
	virtual auto get_at(double_t x
					  , double_t y
					  , double_t z
					  , double_t t) const -> vector3D = 0;
	
	virtual auto get_at(double_t x
					  , double_t y
					  , double_t z
					  , size_t time_index) const -> vector3D = 0;
	virtual ~ISolutionInterpreter() = default;
};