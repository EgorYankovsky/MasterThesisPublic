#pragma once
#include "SolversImport.h"
#include "../ISparseMatrixSolver.h"

class SOLVERS_API LOS final : public ISparseMatrixSolver {
public:
	LOS() { }
	LOS(const double_t& eps
	  , const uint32_t& max_iter) { _eps = eps; _max_iter = max_iter; }
	~LOS() {}

	auto solve(SparseMatrix& A
			 , Vector& b) -> Vector override;
};