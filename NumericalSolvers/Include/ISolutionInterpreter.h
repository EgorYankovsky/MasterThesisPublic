#pragma once

#include <cmath>

using vector3D = std::array<double, 3>;

class ISolutionInterpreter {
public:
	virtual auto get_at(double x
					  , double y
					  , double z
					  , double t) const -> vector3D = 0;
	
	virtual auto get_at(double x
					  , double y
					  , double z
					  , size_t time_index) const -> vector3D = 0;
	virtual ~ISolutionInterpreter() = default;
};