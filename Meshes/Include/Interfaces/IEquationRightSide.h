#pragma once

#include <array>

class IEquationRightSide {
public:
	virtual ~IEquationRightSide() = default;
	virtual auto count(const double&
					 , const double&
					 , const double&
					 , const double&) const noexcept -> std::array<double, 3> = 0;
};