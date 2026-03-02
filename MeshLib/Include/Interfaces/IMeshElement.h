#pragma once

#include <functional>
#include <variant>

#include <MathematicalObjects.h>

#include "MeshImport.h"
#include "../MeshPrimitives.h"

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
	using vector3D = std::array<double_t, 3>;
	using function2D = std::function<double_t(double_t, double_t, double_t)>;
	using function3D = std::function<vector3D(double_t, double_t, double_t, double_t)>;

	class IMeshElement {
	public:
		~IMeshElement() = default;

		// Physical parameters.

		virtual auto mu() const noexcept -> double_t = 0;
		virtual auto sigma() const noexcept -> double_t = 0;
		virtual auto gamma() const noexcept -> double_t = 0;

		// Local matrices generators.

		virtual auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
		virtual auto generate_vector(const std::vector<std::shared_ptr<IPoint>>&, double_t, std::variant<function2D, function3D>) -> Vector = 0;
	};
}