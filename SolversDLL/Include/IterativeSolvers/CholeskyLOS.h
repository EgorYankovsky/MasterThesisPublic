#pragma once
#include "SolversImport.h"
#include "../ISparseMatrixSolver.h"

class SOLVERS_API CholeskyLOS final : public ISparseMatrixSolver {
private:
	void cholesky(SparseMatrix& A);
	auto move_for_cholesky(SparseMatrix& A
						 , const Vector& vector) -> Vector;
	
	void partitial_decomposition(SparseMatrix& A);
	
	auto forward_iteration(SparseMatrix A
						 , Vector b) -> Vector;
	
	auto backward_iteration(SparseMatrix A
						  , Vector b) -> Vector;
public:
	CholeskyLOS() {}
	CholeskyLOS(const double_t& eps
			  , const uint32_t& max_iter) { _eps = eps; _max_iter = max_iter; }
	~CholeskyLOS() {}

	auto solve(SparseMatrix& A
			 , Vector& b) -> Vector override;
};