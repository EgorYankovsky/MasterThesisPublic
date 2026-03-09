#pragma once
#include "../MeshPrimitives.h"
#include "MeshImport.h"

class IParametricSpline {
public:
	virtual ~IParametricSpline() = default;
	virtual auto count(double t) const -> std::shared_ptr<PointXYZ> = 0;
};