#pragma once
#include <cmath>
#include <functional>
#include <array>

using function = std::function<double_t(double_t, double_t, double_t)>;

class INumericalIntegration {
public:
	~INumericalIntegration() = default;
	virtual auto Integrate(const function&) -> double_t = 0;
};