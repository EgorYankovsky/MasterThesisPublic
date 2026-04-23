#pragma once
#include "../Interfaces/IMeshElement.h"
#include "Include/JacobiConverter/JacobiMatrix.h"
#include "Include/Integrations.h"
#include "Include/BasisFunctions.h"

using J = JacobiMatrix;
using vector = std::array<double, 3>;
using matrix = std::array<std::array<double, 3>, 3>;
using cube = std::array<double, 8>;


namespace MeshElements {
	class MESHES_API Hexahedron final : public IMeshElement {
	private:
		size_t _local_matrix_size = 12;
#ifdef _DEBUG
		std::shared_ptr<INumericalIntegration> _integ = std::make_shared<Gauss2>();
#endif
#ifndef _DEBUG
		std::shared_ptr<INumericalIntegration> _integ = std::make_shared<Gauss2>();
#endif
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

		// local variables.
		const std::array<vector3D, 12> lv = { {
		{0.0, -1.0, -1.0}, {0.0,  1.0, -1.0}, {0.0, -1.0,  1.0}, {0.0,  1.0,  1.0},
		{-1.0, 0.0, -1.0}, { 1.0, 0.0, -1.0}, {-1.0, 0.0,  1.0}, { 1.0, 0.0,  1.0},
		{-1.0, -1.0, 0.0}, { 1.0, -1.0, 0.0}, {-1.0,  1.0, 0.0}, { 1.0,  1.0, 0.0} } };

		const std::array<vector3D, 12> w = { {
			{1.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {1.0, 0.0, 0.0},
			{0.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 1.0, 0.0},
			{0.0, 0.0, 1.0}, {0.0, 0.0, 1.0}, {0.0, 0.0, 1.0}, {0.0, 0.0, 1.0},} };

		void declare_locals(const std::vector<std::shared_ptr<IPoint>>&
						  , std::array<double, 8>&
						  , std::array<double, 8>&
						  , std::array<double, 8>&);
	public:
		Hexahedron() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
		Hexahedron(double mu, double gamma, double sigma) :
			_mu(mu), _sigma(sigma), _gamma(gamma) {
		};
		~Hexahedron() {};

		inline auto mu() const noexcept -> double override { return _mu; }
		inline auto sigma() const noexcept -> double override { return _sigma; }
		inline auto gamma() const noexcept -> double override { return _gamma; }

		auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override;
		auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix override;
		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
						   , double  t
						   , std::variant<function2D, function3D>) -> Vector override;

		auto generate_vector(const std::vector<std::shared_ptr<IPoint>>&, double, std::shared_ptr<IEquationRightSide>) -> Vector override;


		auto count_scalar(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> double override {
			throw std::exception("Not implemented");
		};
		auto count_vector(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> std::array<double, 3> override;
	};
}

auto operator* (std::function<double(double, double, double)> f1,
				std::function<double(double, double, double)> f2) -> std::function<double(double, double, double)>;

auto operator+ (std::function<double(double, double, double)> f1,
				std::function<double(double, double, double)> f2) -> std::function<double(double, double, double)>;

auto operator/ (std::function<double(double, double, double)> f1,
				std::function<double(double, double, double)> f2) -> std::function<double(double, double, double)>;

auto operator/ (double c,
				std::function<double(double, double, double)> f) -> std::function<double(double, double, double)>;