#pragma once

#include "..\Mathematical objects\Matrix.h"
#include "..\Mathematical objects\Vector.h"

class Gauss {
private:
public:
	Gauss() {};
	~Gauss() {};

	Vector solve(const Matrix& A, const Vector& b);
};
