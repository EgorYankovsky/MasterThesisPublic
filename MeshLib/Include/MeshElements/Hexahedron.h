#pragma once
#include "../IMeshElement.h"

namespace MeshElements {
	class MESHES_API Hexahedron final : public IMeshElement {
	private:
		double_t _mu;
		double_t _sigma;
		double_t _gamma;
	public:
		Hexahedron() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
		Hexahedron(double_t mu, double_t gamma, double_t sigma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
		};
		~Hexahedron() {};

		inline auto mu() const noexcept -> double_t override { return _mu; }
		inline auto sigma() const noexcept -> double_t override { return _sigma; }
		inline auto gamma() const noexcept -> double_t override { return _gamma; }

		auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix override;
		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
			, double_t  t
			, std::variant<function2D, function3D>) -> Vector override;
	};
}