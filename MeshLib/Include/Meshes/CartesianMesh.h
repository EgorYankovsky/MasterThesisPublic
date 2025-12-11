#pragma once
#include "IMesh.h"

//template <typename T>
class IMeshGenerator;
template <typename T>
class SimpleCartesian3DMeshGenerator;

template<typename T>
class CartesianMesh final : public IMesh {
public:

	friend class SimpleCartesian3DMeshGenerator<T>;
};