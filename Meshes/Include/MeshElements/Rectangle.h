#pragma once
#include "../Interfaces/IMeshElement.h"

namespace MeshElements {
	class MESHES_API Rectangle final : public IMeshElement {
	private:

		double _mu;
		double _sigma;
		double _gamma;

		const std::array<std::array<double, 2>, 2> _g = { {{ 1.0, -1.0},
															{-1.0,  1.0}} };
		const std::array<std::array<double, 2>, 2> _m = { {{2.0, 1.0},
															{1.0, 2.0}} };
		const std::array<std::array<double, 2>, 2> _m2r = { {{1.0, 1.0},
															   {1.0, 3.0}} };

		std::array<std::array<double, 2>, 2> _mrr1;
		const std::array<std::array<double, 2>, 2> _mrr2 = { { {-3.0, 1.0},
																 { 1.0, 1.0} } };

		std::array<std::array<double, 2>, 2> _gr{};
		std::array<std::array<double, 2>, 2> _mr{};
		std::array<std::array<double, 2>, 2> _mz{};
		std::array<std::array<double, 2>, 2> _gz{};
		std::array<std::array<double, 2>, 2> _mrr{};

		void
			generate_local_matrices(const double& r0
				, const double& hr
				, const double& hz
				, const double& d);

	public:

		inline auto mu() const noexcept -> double override { return _mu; }
		inline auto sigma() const noexcept -> double override { return _sigma; }
		inline auto gamma() const noexcept -> double override { return _gamma; }


		Rectangle() : _mu(0.0), _gamma(0.0), _sigma(0.0), _mrr1({}) {};
		Rectangle(double mu, double gamma, double sigma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
		};

		~Rectangle() {};

		auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& points, double  t, std::variant<function2D, function3D> f) -> Vector override;

		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>&, double, std::shared_ptr<IEquationRightSide>) -> Vector override {
			throw std::exception("Not implemented");
		}

		auto count_scalar(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> double override;
		auto count_vector(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> std::array<double, 3> override {
			throw std::exception("Not implemented");
		};

	};
}