#pragma once
#include "IMesh.h"

class SimpleCartesian3DMeshGenerator;

class CartesianMesh final : public IMesh {
public:

	friend class SimpleCartesian3DMeshGenerator;// <T>;
};