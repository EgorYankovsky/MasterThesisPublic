#pragma once
#include "pch.h"
#include "TimeSchemes.h"

//static auto generate_matrix_portrait(const std::vector<std::vector<size_t>>& elements_indexes, const size_t vertexes_amount) -> SparseMatrix {
//	throw std::exception("Not implemented static generate_matrix_portrait");
//}

class INumericalMethod {
protected:
	virtual void solve_parabolic() = 0;
	virtual void solve_elliptical() = 0;
	virtual void commit_boundary_conditions(SparseMatrix&, Vector&, const double_t&) = 0;
public:
	virtual ~INumericalMethod() = default;
	virtual void set_solver(std::shared_ptr<ISolver>) = 0;
	virtual void set_time_scheme(std::shared_ptr<ITimeScheme>) = 0;
	virtual void solve() = 0;
	virtual auto get_solution() const -> const std::vector<Vector>& = 0;
};