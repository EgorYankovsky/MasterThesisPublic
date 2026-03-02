#pragma once
#include "../Interfaces/IMeshElement.h"
#include "Include/JacobiConverter/JacobiMatrix.h"
#include "Include/Integrations.h"
#include "Include/BasisFunctions.h"

using J = JacobiMatrix;

namespace MeshElements {
	class MESHES_API Hexahedron final : public IMeshElement {
	private:
		size_t _local_matrix_size = 12;
		std::shared_ptr<INumericalIntegration> _integ = std::make_shared<Gauss3>();
		double_t _mu;
		double_t _sigma;
		double_t _gamma;

		void declare_locals(const std::vector<std::shared_ptr<IPoint>>&
						  , std::array<double_t, 8>&
						  , std::array<double_t, 8>&
						  , std::array<double_t, 8>&);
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

auto operator* (std::function<double_t(double_t, double_t, double_t)> f1,
				std::function<double_t(double_t, double_t, double_t)> f2) -> std::function<double_t(double_t, double_t, double_t)>;

auto operator+ (std::function<double_t(double_t, double_t, double_t)> f1,
				std::function<double_t(double_t, double_t, double_t)> f2) -> std::function<double_t(double_t, double_t, double_t)>;

auto operator/ (std::function<double_t(double_t, double_t, double_t)> f1,
				std::function<double_t(double_t, double_t, double_t)> f2) -> std::function<double_t(double_t, double_t, double_t)>;

auto operator/ (double_t c,
				std::function<double_t(double_t, double_t, double_t)> f) -> std::function<double_t(double_t, double_t, double_t)>;