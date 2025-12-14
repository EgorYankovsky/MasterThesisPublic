#pragma once
#include "pch.h"
#include "../MeshPrimitives.h"

class ICurveSpline {
public:
	virtual ~ICurveSpline() = default;
	virtual auto count(double_t t) const -> std::shared_ptr<PointXYZ> = 0;
};