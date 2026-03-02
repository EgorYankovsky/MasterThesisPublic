#pragma once
#include <array>
#include "../Interfaces/IMeshElement.h"

namespace MeshElements {
	class MESHES_API Parallelepiped final : public IMeshElement {
	private:

		double_t _mu;
		double_t _sigma;
		double_t _gamma;

		const std::array<std::array<double_t, 4>, 4> G1 = { {{ 2.0,  1.0, -2.0, -1.0},
															 { 1.0,  2.0, -1.0, -2.0},
															 {-2.0, -1.0,  2.0,  1.0},
															 {-1.0, -2.0,  1.0,  2.0}} };

		const std::array<std::array<double_t, 4>, 4> G2 = { {{ 2.0, -2.0,  1.0, -1.0},
															 {-2.0,  2.0, -1.0,  1.0},
															 { 1.0, -1.0,  2.0, -2.0},
															 {-1.0,  1.0, -2.0,  2.0}} };

		const std::array<std::array<double_t, 4>, 4> G3 = { {{-2.0,  2.0, -1.0,  1.0},
															 {-1.0,  1.0, -2.0,  2.0},
															 { 2.0, -2.0,  1.0, -1.0},
															 { 1.0, -1.0,  2.0, -2.0}} };

		const std::array<std::array<double_t, 4>, 4> D = { {{4.0, 2.0, 2.0, 1.0},
															{2.0, 4.0, 1.0, 2.0},
															{2.0, 1.0, 4.0, 2.0},
															{1.0, 2.0, 2.0, 4.0}} };

	public:

		inline auto mu() const noexcept -> double_t override { return _mu; }
		inline auto sigma() const noexcept -> double_t override { return _sigma; }
		inline auto gamma() const noexcept -> double_t override { return _gamma; }

		Parallelepiped() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
		Parallelepiped(double_t mu, double_t gamma, double_t sigma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
		};

		~Parallelepiped() {};

		auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
			, double_t  t
			, std::variant<function2D, function3D> f) -> Vector override;
	};
}