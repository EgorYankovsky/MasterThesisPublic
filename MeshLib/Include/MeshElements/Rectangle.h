#pragma once
#include "../Interfaces/IMeshElement.h"

namespace MeshElements {
	class MESHES_API Rectangle final : public IMeshElement {
	private:

		double_t _mu;
		double_t _sigma;
		double_t _gamma;

		const std::array<std::array<double_t, 2>, 2> _g = { {{ 1.0, -1.0},
															{-1.0,  1.0}} };
		const std::array<std::array<double_t, 2>, 2> _m = { {{2.0, 1.0},
															{1.0, 2.0}} };
		const std::array<std::array<double_t, 2>, 2> _m2r = { {{1.0, 1.0},
															   {1.0, 3.0}} };

		std::array<std::array<double_t, 2>, 2> _mrr1;
		const std::array<std::array<double_t, 2>, 2> _mrr2 = { { {-3.0, 1.0},
																 { 1.0, 1.0} } };

		std::array<std::array<double_t, 2>, 2> _gr{};
		std::array<std::array<double_t, 2>, 2> _mr{};
		std::array<std::array<double_t, 2>, 2> _mz{};
		std::array<std::array<double_t, 2>, 2> _gz{};
		std::array<std::array<double_t, 2>, 2> _mrr{};

		void
			generate_local_matrices(const double_t& r0
				, const double_t& hr
				, const double_t& hz
				, const double_t& d);

	public:

		inline auto mu() const noexcept -> double_t override { return _mu; }
		inline auto sigma() const noexcept -> double_t override { return _sigma; }
		inline auto gamma() const noexcept -> double_t override { return _gamma; }


		Rectangle() : _mu(0.0), _gamma(0.0), _sigma(0.0), _mrr1({}) {};
		Rectangle(double_t mu, double_t gamma, double_t sigma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
		};

		/*
		Rectangle(const std::vector<std::shared_ptr<IPoint>>& points, double_t mu, double_t sigma, double_t gamma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
			decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
			decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
			_r0 = p0->r; _z0 = p0->z; _r1 = p3->r; _z1 = p3->z;
			_hr = p3->r - p0->r;
			_hz = p3->z - p0->z;
			_d = _r0 / _hr;
			_mr1 = { { {(1.0 + _d) * (1.0 + _d), -_d * (1.0 + _d)},
						{      -_d * (1.0 + _d),         _d * _d} } };
			for (size_t i(0); i < 2; i++)
				for (size_t j(0); j < 2; j++) {
					_gr[i][j] = ((_r0 + _hr * 0.5) / _hr) * _g[i][j];
					_mr[i][j] = (_hr / 6.0) * (_r0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
					_gz[i][j] = _g[i][j] / _hz;
					_mz[i][j] = (_hz / 6.0) * _mz[i][j];
					_mrr[i][j] = log(1.0 + 1.0 / _d) * _mr1[i][j] - _d * _g[i][j] + 0.5 * _mr2[i][j];
				}
		}

		Rectangle(const std::vector<std::shared_ptr<IPoint>>& points) : _mu(0.0), _sigma(0.0), _gamma(0.0) {
			decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
			decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
			_r0 = p0->r; _z0 = p0->z; _r1 = p3->r; _z1 = p3->z;
			_hr = p3->r - p0->r;
			_hz = p3->z - p0->z;
			_d = _r0 / _hr;
			_mr1 = { { {(1.0 + _d) * (1.0 + _d), -_d * (1.0 + _d)},
						{      -_d * (1.0 + _d),         _d * _d} } };
			for (size_t i(0); i < 2; i++)
				for (size_t j(0); j < 2; j++) {
					_gr[i][j] = ((_r0 + _hr * 0.5) / _hr) * _g[i][j];
					_mr[i][j] = (_hr / 6.0) * (_r0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
					_gz[i][j] = _g[i][j] / _hz;
					_mz[i][j] = (_hz / 6.0) * _mz[i][j];
					_mrr[i][j] = log(1.0 + 1.0 / _d) * _mr1[i][j] - _d * _g[i][j] + 0.5 * _mr2[i][j];
				}
		}*/

		~Rectangle() {};

		auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& points, double_t  t, std::variant<function2D, function3D> f) -> Vector override;
	};
}