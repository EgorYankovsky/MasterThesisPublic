#pragma once

#include "IPreconditioner.h"

class Jacobi final : IPreconditioner {
public:
	Jacobi() {}
	~Jacobi() {}
	void precondition(SparseMatrix&, Vector&) const override;
};