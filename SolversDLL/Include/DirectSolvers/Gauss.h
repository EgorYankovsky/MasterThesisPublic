#pragma once
#include "pch.h"
#include "../ISparseMatrixSolver.h"

class SOLVERSDLL_API Gauss final {
public:
	Gauss() {}
	~Gauss() {}
	auto solve(DenseMatrix& A, Vector& b) -> Vector;
};