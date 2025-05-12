#pragma once

#include "ISolver.h"

class MCG final : public ISolver {
public:
	MCG() {};
	MCG(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; };
	~MCG() {};

	GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};
