#pragma once

#include "pch.h"

class Gauss {
private:
public:
	Gauss() {};
	~Gauss() {};
	auto solve(const DenseMatrix& A, const Vector& b) -> Vector;
};
