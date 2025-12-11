#pragma once
#include "pch.h"
#include "../IMeshElement.h"

class Rectangle final : public IMeshElement {
private:
	double_t _mu;
	double_t _sigma;
	double_t _gamma;
public:
	Rectangle() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
	Rectangle(double_t mu,	double_t sigma, double_t gamma) : 
			 _mu(mu), _sigma(sigma), _gamma(gamma) {};
	~Rectangle() {};
	auto generate_stiffness_matrix() const -> DenseMatrix override;
	auto generate_mass_matrix() const -> DenseMatrix override;
	auto generate_potential_matrix() const -> DenseMatrix override;
	auto generate_vector() const -> Vector override;
};