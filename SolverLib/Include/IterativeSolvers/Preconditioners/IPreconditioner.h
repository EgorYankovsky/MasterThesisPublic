#pragma once

#include <MathematicalObjects.h>

class IPreconditioner {
public:
	~IPreconditioner() = default;
	virtual void precondition(SparseMatrix&, Vector&) const = 0;
};