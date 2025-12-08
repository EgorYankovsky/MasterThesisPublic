#pragma once

#include "../ISolver.h"

class MCG final : public ISolver {
private:
	void jacobi_preconditioning(GlobalMatrix& A, GlobalVector& b, const std::vector<double_t>& D);
public:
	MCG() {};
	MCG(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; };
	~MCG() {};

	GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};
