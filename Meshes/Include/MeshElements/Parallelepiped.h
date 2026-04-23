#pragma once
#include <array>
#include "../Interfaces/IMeshElement.h"

namespace MeshElements {
	class MESHES_API Parallelepiped final : public IMeshElement {
	private:

		double _mu;
		double _sigma;
		double _gamma;

		const std::array<std::array<double, 4>, 4> G1 = { {{ 2.0,  1.0, -2.0, -1.0},
															 { 1.0,  2.0, -1.0, -2.0},
															 {-2.0, -1.0,  2.0,  1.0},
															 {-1.0, -2.0,  1.0,  2.0}} };

		const std::array<std::array<double, 4>, 4> G2 = { {{ 2.0, -2.0,  1.0, -1.0},
															 {-2.0,  2.0, -1.0,  1.0},
															 { 1.0, -1.0,  2.0, -2.0},
															 {-1.0,  1.0, -2.0,  2.0}} };

		const std::array<std::array<double, 4>, 4> G3 = { {{-2.0,  2.0, -1.0,  1.0},
															 {-1.0,  1.0, -2.0,  2.0},
															 { 2.0, -2.0,  1.0, -1.0},
															 { 1.0, -1.0,  2.0, -2.0}} };

		const std::array<std::array<double, 4>, 4> D = { {{4.0, 2.0, 2.0, 1.0},
														  {2.0, 4.0, 1.0, 2.0},
														  {2.0, 1.0, 4.0, 2.0},
														  {1.0, 2.0, 2.0, 4.0}} };

	public:

		inline auto mu() const noexcept -> double override { return _mu; }
		inline auto sigma() const noexcept -> double override { return _sigma; }
		inline auto gamma() const noexcept -> double override { return _gamma; }

		Parallelepiped() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
		Parallelepiped(double mu, double gamma, double sigma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
		};

		~Parallelepiped() {};

		auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
			, double  t
			, std::variant<function2D, function3D> f) -> Vector override;

		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>&, double, std::shared_ptr<IEquationRightSide>) -> Vector override {
				throw std::exception("Not implemented");
		}

		auto count_scalar(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> double override {
			throw std::exception("Not implemented");
		};
		auto count_vector(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> std::array<double, 3> override;

	};
}