#pragma once
#include <cmath>
#include <vector>
#include <memory>
#include <functional>

#include "TimeSchemes.h"

using vector3D   = std::array<double_t, 3>;
using function2D = std::function<double_t(double_t, double_t, double_t)>;
using function3D = std::function<vector3D(double_t, double_t, double_t, double_t)>;

class INumericalMethod {
protected:
	virtual void solve_parabolic() = 0;
	virtual void solve_elliptical() = 0;
	virtual void commit_boundary_conditions(SparseMatrix&, Vector&, const double_t&) = 0;
public:
	virtual ~INumericalMethod() = default;
	virtual void set_solver(std::shared_ptr<ISparseMatrixSolver>) = 0;
	virtual void set_time_scheme(std::shared_ptr<ITimeScheme>) = 0;
	virtual void solve() = 0;
	virtual auto get_solution() const -> const std::vector<Vector>& = 0;
};