#pragma once
#include "pch.h"
#include "..\INumericalMethod.h"

class VectorFEM : public INumericalMethod {
private:
	std::function<double_t(double_t, double_t, double_t)> _right_side;
	std::vector<std::function<double_t(double_t, double_t, double_t)>> _boundary_conditions_I;
	std::vector<std::function<double_t(double_t, double_t, double_t)>> _boundary_conditions_II;

	std::shared_ptr<ISolver> _solver;
	std::shared_ptr<IMesh> _mesh;
	std::shared_ptr<ITimeScheme> _time_scheme;
	std::vector<Vector> _solution;
	VectorFEM() : _solver(nullptr_t()), _mesh(nullptr_t()), _time_scheme(nullptr_t()) {}
	VectorFEM(std::shared_ptr<IMesh> mesh, std::shared_ptr<ITimeScheme> time_scheme) :
		_solver(nullptr_t()), _mesh(mesh), _time_scheme(time_scheme) {
	}

	[[deprecated]]
	VectorFEM(std::shared_ptr<ISolver> solver, std::shared_ptr<IMesh> mesh, std::shared_ptr<ITimeScheme> time_scheme) :
		_solver(solver), _mesh(mesh), _time_scheme(time_scheme) {
	}
	void solve_parabolic() override;
	void solve_elliptical() override;

	auto generate_matrix() -> SparseMatrix;
	auto generate_vector() -> Vector;

	void commit_boundary_conditions(SparseMatrix& M, Vector& v, const double_t& t) override;
public:
	[[deprecated]]
	static auto create(std::shared_ptr<IMesh> mesh,
		std::shared_ptr<ISolver> solver,
		std::shared_ptr<ITimeScheme> time_scheme = nullptr_t()) -> VectorFEM {
		// Shall I check that mesh is correct?
		// if something gg then return empty object
		if (false) return VectorFEM();
		//return VectorFEM(solver, mesh, time_scheme);
		return VectorFEM();
	}


	static auto create(std::shared_ptr<IMesh> mesh,
					   std::shared_ptr<ITimeScheme> time_scheme = nullptr_t()) -> VectorFEM {
		// Shall I check that mesh is correct?
		// if something gg then return empty object
		if (false) return VectorFEM();
		return VectorFEM(mesh, time_scheme);
	}
	~VectorFEM() {}

	inline void set_solver(std::shared_ptr<ISolver> solver) override { _solver = solver; }
	inline void set_time_scheme(std::shared_ptr<ITimeScheme> time_scheme) override { _time_scheme = time_scheme; }

	void solve() override;
	auto get_solution() const -> const std::vector<Vector>& override;
};