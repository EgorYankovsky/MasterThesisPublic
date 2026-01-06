#pragma once
#include "SolversImport.h"
#include "../ISparseMatrixSolver.h"

class SOLVERS_API MCG final : public ISparseMatrixSolver {
	void jacobi_preconditioning(SparseMatrix&
							  , Vector&
							  , const std::vector<double_t>&);
public:
	MCG() {}
	MCG(const double_t& eps
	  , const uint32_t& max_iter) { _eps = eps; _max_iter = max_iter; }
	~MCG() {}

	auto solve(SparseMatrix&
			 , Vector&) -> Vector override;
};