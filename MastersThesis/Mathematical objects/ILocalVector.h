#pragma once

#include <cmath>

class ILocalVector {
public:
	virtual size_t get_size() const = 0;
	virtual double_t operator()(size_t i) const = 0;
	~ILocalVector() = default;
};