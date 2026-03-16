#pragma once
#include "MeshImport.h"
#include "../MeshPrimitives.h"

class ISurfaceSpline {
public:
	virtual ~ISurfaceSpline() = default;
	virtual auto count(const double&, const double&) const -> double = 0;
};