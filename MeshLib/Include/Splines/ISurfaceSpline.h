#pragma once
#include "MeshImport.h"
#include "../MeshPrimitives.h"

class ISurfaceSpline {
public:
	virtual ~ISurfaceSpline() = default;
	virtual auto count(const double_t&, const double_t&) const -> double_t = 0;
};