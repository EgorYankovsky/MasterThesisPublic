#pragma once

#include "..\Mathematical objects\GlobalMatrix.h"
#include "..\Mathematical objects\GlobalVector.h"

class ITimeScheme {
protected:
	int16_t _time_basis = -1;
public:
	virtual void apply(GlobalMatrix& m, GlobalVector& v) = 0;
	virtual ~ITimeScheme() = default;
};