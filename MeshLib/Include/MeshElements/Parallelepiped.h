#pragma once
#include "pch.h"
#include "../IMeshElement.h"

class Parallelepiped final : public IMeshElement {
private:
	double_t _mu;
	double_t _sigma;
	double_t _gamma; 
public:
	Parallelepiped() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
	Parallelepiped(double_t mu, double_t sigma, double_t gamma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) {
	};
	~Parallelepiped() {};
	auto generate_stiffness_matrix() const -> DenseMatrix override;
	auto generate_mass_matrix() const -> DenseMatrix override;
	auto generate_potential_matrix() const -> DenseMatrix override;
	auto generate_vector() const -> Vector override;
};