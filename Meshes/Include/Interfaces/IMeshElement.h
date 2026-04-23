#pragma once

#include <functional>
#include <variant>

#include <MathematicalObjects.h>

#include "MeshImport.h"
#include "../MeshPrimitives.h"
//#include "Include/RightSides.h"
#include "Include/Interfaces/IEquationRightSide.h"

/*
All points local indexes sorts according following rules:
1. 2D

   2                   3
	*----------------*
	|				 |
	|				 |
	|				 |
	|				 |
	|				 |
	*----------------*
   0                  1

   
2. 3D

		6						 7
         *----------------------*
        /|                     /|
       / |                    / |
      /  |                   /  |
     /   |                  /   |
    /    |                 /    |
 4 *----------------------* 5   |
   |   2 *----------------|-----* 3
   |    /                 |    /
   |   /                  |   /
   |  /                   |  /
   | /                    | /
   |/                     |/
   *----------------------*
  0                        1


*/

namespace MeshElements {
	using vector3D = std::array<double, 3>;
	using function2D = std::function<double(double, double, double)>;
	using function3D = std::function<vector3D(double, double, double, double)>;

	class IMeshElement {
	protected:
		auto w(const double& tau) -> double { return tau; }
		auto w_(const double& tau) -> double { return 1.0 - tau; }
	public:
		~IMeshElement() = default;

		// Physical parameters.

		virtual auto mu() const noexcept -> double = 0;
		virtual auto sigma() const noexcept -> double = 0;
		virtual auto gamma() const noexcept -> double = 0;

		// Local matrices generators.

		virtual auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_vector(const std::vector<std::shared_ptr<IPoint>>&, double, std::variant<function2D, function3D>) -> Vector = 0;
		virtual auto generate_vector(const std::vector<std::shared_ptr<IPoint>>&, double, std::shared_ptr<IEquationRightSide>) -> Vector = 0;

		// Functions, that counts value on finite element.

		virtual auto count_scalar(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> double = 0;
		virtual auto count_vector(const std::vector<double>&, const std::vector<std::shared_ptr<IPoint>>&, std::shared_ptr<IPoint>) -> std::array<double, 3> = 0;
	};
}