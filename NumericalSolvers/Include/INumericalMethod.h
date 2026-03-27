#pragma once
#include <cmath>
#include <vector>
#include <memory>
#include <functional>

#include "TimeSchemes.h"
//#include "IEquationRightSide.h"
#include "Include/RightSides.h"

using vector3D   = std::array<double, 3>;
using function2D = std::function<double(double, double, double)>;
using function3D = std::function<vector3D(double, double, double, double)>;

class INumericalMethod {
protected:
	virtual void solve_parabolic() = 0;
	virtual void solve_elliptical() = 0;
	virtual void commit_boundary_conditions(SparseMatrix&, Vector&, const double&) = 0;
public:
	virtual ~INumericalMethod() = default;
	virtual void set_solver(std::shared_ptr<ISparseMatrixSolver>) = 0;
	virtual void set_time_scheme(std::shared_ptr<ITimeScheme>) = 0;
	virtual void solve() = 0;
	virtual auto get_solution() const -> const std::vector<Vector>& = 0;
	virtual auto get_space_mesh() const -> std::shared_ptr<ISpaceMesh> = 0;
	virtual auto get_time_mesh() const -> std::shared_ptr<TimeMesh> = 0;

	virtual void set_right_side(std::variant<function2D, function3D>) = 0;
	virtual void set_right_side(std::shared_ptr<IEquationRightSide>) = 0;
};