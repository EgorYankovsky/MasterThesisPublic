#pragma once
#include "pch.h"

#include <variant>
#include <functional>
#include <MathematicalObjects.h>

/*
All points indexes are sorts according following rules:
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

using vector3D   = std::array<double_t, 3>;
using function2D = std::function<double_t(double_t, double_t, double_t)>;
using function3D = std::function<vector3D(double_t, double_t, double_t, double_t)>;

class IMeshElement {
public:
	~IMeshElement() = default;
	virtual auto generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
	virtual auto generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
	virtual auto generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix = 0;
	virtual auto generate_vector(const std::vector<std::shared_ptr<IPoint>>& , double_t, std::variant<function2D, function3D>) -> Vector = 0;
};