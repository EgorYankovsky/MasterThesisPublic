#pragma once

#include <unordered_set>

#include "..\INumericalMethod.h"
#include "NumericalSolversImport.h"

class NUMERICAL_SOLVERS_API VectorFEM : public INumericalMethod {
private:

	// Equation parameters
	std::shared_ptr<const function3D> _right_side;
	std::shared_ptr<IEquationRightSide> _right_side_new;
	std::shared_ptr<const function3D> _initial_conditions;
	std::shared_ptr<const std::vector<function3D>> _boundary_conditions_I;
	std::shared_ptr<const std::vector<function3D>> _boundary_conditions_II;
	std::shared_ptr<const std::vector<function3D>> _boundary_conditions_III;


	// Time mesh tools
	//std::shared_ptr<std::vector<double>> _times;
	std::shared_ptr<TimeMesh> _time_mesh;
	std::shared_ptr<ITimeScheme> _time_scheme;

	// Space mesh tools
	std::shared_ptr<ISpaceMesh> _mesh;
	std::shared_ptr<ISpaceMesh> _previous_mesh;

	// Solvution tools
	std::shared_ptr<ISparseMatrixSolver> _solver;
	std::vector<Vector> _solution;
	
	VectorFEM() : _solver(nullptr_t()), _mesh(nullptr_t()), _time_scheme(nullptr_t()) {}
	VectorFEM(std::shared_ptr<ISpaceMesh> mesh, std::shared_ptr<ITimeScheme> time_scheme) :
		_solver(nullptr_t()), _mesh(mesh), _time_scheme(time_scheme) {
	}

	[[deprecated]]
	VectorFEM(std::shared_ptr<ISparseMatrixSolver> solver, std::shared_ptr<ISpaceMesh> mesh, std::shared_ptr<ITimeScheme> time_scheme) :
		_solver(solver), _mesh(mesh), _time_scheme(time_scheme) {
	}

	VectorFEM(std::shared_ptr<ISpaceMesh> mesh
			, std::shared_ptr<const function3D> right_side
			, std::shared_ptr<const std::vector<function3D>> boundary_conditions_I
			, std::shared_ptr<const std::vector<function3D>> boundary_conditions_II
			, std::shared_ptr<const std::vector<function3D>> boundary_conditions_III
			, std::shared_ptr<ITimeScheme> time_scheme
			, std::shared_ptr<const function3D> initial_conditions
			, std::shared_ptr<TimeMesh> times) :
			  _mesh(mesh)
			, _right_side(right_side)
			, _boundary_conditions_I(boundary_conditions_I)
			, _boundary_conditions_II(boundary_conditions_II)
			, _boundary_conditions_III(boundary_conditions_III)
			, _time_scheme(time_scheme)
			, _initial_conditions(initial_conditions)
			, _time_mesh(times) { }

	VectorFEM(std::shared_ptr<ISpaceMesh> mesh
			, std::shared_ptr<const function3D> right_side
			, std::shared_ptr<const std::vector<function3D>> boundary_conditions_I
			, std::shared_ptr<const std::vector<function3D>> boundary_conditions_II
			, std::shared_ptr<const std::vector<function3D>> boundary_conditions_III
			, std::shared_ptr<ITimeScheme> time_scheme
			, std::shared_ptr<const function3D> initial_conditions
			, std::shared_ptr<TimeMesh> times
			, std::shared_ptr<ISpaceMesh> previous_mesh) :
			  _mesh(mesh)
			, _right_side(right_side)
			, _boundary_conditions_I(boundary_conditions_I)
			, _boundary_conditions_II(boundary_conditions_II)
			, _boundary_conditions_III(boundary_conditions_III)
			, _time_scheme(time_scheme)
			, _initial_conditions(initial_conditions)
			, _time_mesh(times)
			, _previous_mesh(previous_mesh) { }


	void solve_parabolic() override;
	void solve_elliptical() override;

	void generate_matrix_G(const SparseMatrix&, SparseMatrix&);
	void generate_matrix_M(const SparseMatrix&, SparseMatrix&);
	void generate_vector(const double&, Vector&);
	
	//auto generate_vector() -> Vector;

	void commit_boundary_conditions(SparseMatrix& M, Vector& v, const double& t) override;
	void commit_boundary_conditions_hex(SparseMatrix& M, Vector& v, const double& t);

public:
	[[deprecated]]
	static auto create(std::shared_ptr<ISpaceMesh> mesh
					 , std::shared_ptr<ISparseMatrixSolver> solver
					 , std::shared_ptr<ITimeScheme> time_scheme = nullptr_t()) -> VectorFEM {
		// Shall I check that mesh is correct?
		// if something gg then return empty object
		if (false) return VectorFEM();
		//return VectorFEM(solver, mesh, time_scheme);
		return VectorFEM();
	}

	static auto create(const std::shared_ptr<ISpaceMesh>& mesh
					 , std::shared_ptr<const function3D> right_side
					 , std::shared_ptr<const std::vector<function3D>> boundary_conditions_I
					 , std::shared_ptr<const std::vector<function3D>> boundary_conditions_II
					 , std::shared_ptr<const std::vector<function3D>> boundary_conditions_III
					 , std::shared_ptr<ITimeScheme> time_scheme = nullptr_t()
					 , std::shared_ptr<const function3D> initial_condition = nullptr_t()
					 , std::shared_ptr<TimeMesh> times = nullptr_t()) -> NUMERICAL_SOLVERS_API VectorFEM {
		// Shall I check that mesh is correct?
		// if something gg then return empty object
		if (false) return VectorFEM();
		return VectorFEM(mesh
					   , right_side
					   , boundary_conditions_I
					   , boundary_conditions_II
					   , boundary_conditions_III
					   , time_scheme
					   , initial_condition
					   , times);
	}

	// Multiple field constructor.
	static auto create(const std::shared_ptr<ISpaceMesh>& mesh
					 , std::shared_ptr<const function3D> right_side
					 , std::shared_ptr<const std::vector<function3D>> boundary_conditions_I
					 , std::shared_ptr<const std::vector<function3D>> boundary_conditions_II
					 , std::shared_ptr<const std::vector<function3D>> boundary_conditions_III
					 , std::shared_ptr<ITimeScheme> time_scheme = nullptr_t()
					 , std::shared_ptr<const function3D> initial_condition = nullptr_t()
					 , std::shared_ptr<TimeMesh> times = nullptr_t()
					 , std::shared_ptr<ISpaceMesh> previous_mesh = nullptr_t()) -> NUMERICAL_SOLVERS_API VectorFEM {
		// Shall I check that mesh is correct?
		// if something gg then return empty object
		if (false) return VectorFEM();
		return VectorFEM(mesh
					   , right_side
					   , boundary_conditions_I
					   , boundary_conditions_II
					   , boundary_conditions_III
					   , time_scheme
					   , initial_condition
					   , times
					   , previous_mesh);
	}


	~VectorFEM() {}

	inline void set_solver(std::shared_ptr<ISparseMatrixSolver> solver) override { _solver = solver; }
	inline void set_time_scheme(std::shared_ptr<ITimeScheme> time_scheme) override { _time_scheme = time_scheme; }

	void solve() override;
	auto get_solution() const -> const std::vector<Vector>& override;
	inline auto get_space_mesh() const -> std::shared_ptr<ISpaceMesh> override { return _mesh; }
	inline auto get_time_mesh() const -> std::shared_ptr<TimeMesh> override { return _time_mesh; }

	void set_right_side(std::variant<function2D,function3D> f) {
		auto conv_f = std::get<function3D>(f);
		_right_side = std::make_shared<const function3D>(conv_f);
	}

	void set_right_side(std::shared_ptr<IEquationRightSide> right_side) override {
		_right_side_new = right_side;
	}
};