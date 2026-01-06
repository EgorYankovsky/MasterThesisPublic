#pragma once
#include <MathematicalObjects.h>
#include "SolversImport.h"

class SOLVERS_API Gauss final {
public:
	Gauss() {}
	~Gauss() {}
	auto solve(DenseMatrix& A, Vector& b) -> SOLVERS_API Vector;
};