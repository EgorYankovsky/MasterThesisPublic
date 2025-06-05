#pragma once

#include <filesystem>
#include <chrono>

#include "..\Mathematical objects\GlobalMatrix.h"
#include "..\Mathematical objects\GlobalVector.h"

class ISolver {
protected:
	double_t _eps = 1E-15;
	uint32_t _max_iter = 10'000;
public:
	virtual GlobalVector solve(GlobalMatrix A, GlobalVector b) = 0;
	virtual ~ISolver() = default;
};
