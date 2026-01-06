#pragma once
#include "SolversImport.h"
#include "../ISparseMatrixSolver.h"

class SOLVERS_API LULOS final : public ISparseMatrixSolver {
private:
	void jacobi_preconditioning(SparseMatrix&
							  , Vector&
							  , const std::vector<double_t>&);

	void partitial_lu(SparseMatrix& A);
	
	auto forward(const SparseMatrix& A
			   , const Vector& b) -> Vector;
	
	auto backward(const SparseMatrix& A
				, const Vector& b) -> Vector;
public:
	LULOS() {}
	LULOS(const double_t& eps
		, const uint32_t& max_iter) { _eps = eps; _max_iter = max_iter; }
	~LULOS() {}


	auto solve(SparseMatrix& A
			 , Vector& b) -> Vector override;
};