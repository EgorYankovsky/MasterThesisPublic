#pragma once

#include "pch.h"

class ISolver {
protected:
	double_t _eps = 1E-15;
	uint32_t _max_iter = 10'000;
public:
	virtual auto solve(SparseMatrix A, Vector b) -> Vector = 0;
	virtual ~ISolver() = default;
};
