#pragma once
#include "pch.h"

#include <MathematicalObjects.h>

class IMeshElement {
public:
	~IMeshElement() = default;
	virtual auto generate_stiffness_matrix() const -> DenseMatrix = 0;
	virtual auto generate_mass_matrix() const -> DenseMatrix = 0;
	virtual auto generate_potential_matrix() const -> DenseMatrix = 0;
	virtual auto generate_vector() const -> Vector = 0;
};