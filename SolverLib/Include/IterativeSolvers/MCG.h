#pragma once

#include "../ISolver.h"

class MCG final : public ISolver {
private:

	// IPreconditioneer ??

	void jacobi_preconditioning(SparseMatrix& A, Vector& b, const std::vector<double_t>& D);
public:
	MCG() {};
	MCG(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; };
	~MCG() {};

	auto solve(SparseMatrix A, Vector b) -> Vector override;
};
