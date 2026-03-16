#pragma once
#include <cmath>
#include <functional>
#include <array>

using function = std::function<double(double, double, double)>;

class INumericalIntegration {
public:
	~INumericalIntegration() = default;
	virtual auto Integrate(const function&) -> double = 0;
};