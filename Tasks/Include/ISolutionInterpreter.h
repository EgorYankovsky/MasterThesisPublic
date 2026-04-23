#pragma once

#include <cmath>
#include <cassert>

using vector3D = std::array<double, 3>;

class ISolutionInterpreter {
public:
	virtual auto get_at(const double& x
					  , const double& y
					  , const double& z
					  , const double& t) const -> vector3D = 0;
	virtual auto get_at(const double& x
					  , const double& y
					  , const double& z
					  , const double& radius
					  , const double& t) const -> vector3D = 0;
	virtual ~ISolutionInterpreter() = default;
};