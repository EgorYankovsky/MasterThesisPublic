#pragma once

#include <cmath>

class ILocalMatrix {
public:
	virtual size_t get_size() const = 0;
	virtual double_t operator() (size_t i, size_t j) const = 0;
	ILocalMatrix() {}
	~ILocalMatrix() = default;
};
