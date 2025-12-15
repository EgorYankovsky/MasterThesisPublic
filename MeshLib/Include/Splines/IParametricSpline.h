#pragma once
#include "pch.h"
#include "../MeshPrimitives.h"

class IParametricSpline {
public:
	virtual ~IParametricSpline() = default;
	virtual auto count(double_t t) const -> std::shared_ptr<PointXYZ> = 0;
};