#pragma once
#include "pch.h"
#include "../IMeshElement.h"

class Parallelepiped final : public IMeshElement {
private:
	double_t _mu;
	double_t _sigma;
	double_t _gamma; 
public:
	// Just for testing
	inline auto mu() const noexcept -> double_t { return _mu; }
	inline auto sigma() const noexcept -> double_t { return _sigma; }
	inline auto gamma() const noexcept -> double_t { return _gamma; }

	Parallelepiped() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
	Parallelepiped(double_t mu, double_t sigma, double_t gamma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) {
	};
	~Parallelepiped() {};
	
	auto generate_stiffness_matrix() const -> DenseMatrix override {
		throw std::exception("Parallelepiped::generate_stiffness_matrix not implemented.");
	}
	auto generate_mass_matrix() const -> DenseMatrix override {
		throw std::exception("Parallelepiped::generate_mass_matrix not implemented.");
	}
	auto generate_potential_matrix() const -> DenseMatrix override {
		throw std::exception("Parallelepiped::generate_potential_matrix not implemented.");
	}
	auto generate_vector() const -> Vector override {
		throw std::exception("Parallelepiped::generate_vector not implemented.");
	}
};