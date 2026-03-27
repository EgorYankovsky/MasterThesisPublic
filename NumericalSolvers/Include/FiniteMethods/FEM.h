#pragma once

#include <MeshHeader.h>
#include <Solvers.h>

#include "NumericalSolversImport.h"
#include "..\INumericalMethod.h"

class NUMERICAL_SOLVERS_API FEM : public INumericalMethod {
private:

	// Induction loop parameters.
	double _J;
	double _radius;

	// Necessary functions.

	std::shared_ptr<const function2D> _right_side;
	std::shared_ptr<const function2D> _initial_conditions;
	std::shared_ptr<const std::vector<function2D>> _boundary_conditions_I;
	std::shared_ptr<const std::vector<function2D>> _boundary_conditions_II;
	std::shared_ptr<const std::vector<function2D>> _boundary_conditions_III;

	// Time partition.
	std::shared_ptr<TimeMesh> _time_mesh;

	// SLAE solver.
	std::shared_ptr<ISparseMatrixSolver> _solver;
	std::shared_ptr<ISpaceMesh> _mesh;
	std::shared_ptr<ITimeScheme> _time_scheme;
	std::vector<Vector> _solution;
	FEM() : _solver(nullptr_t()), _mesh(nullptr_t()), _time_scheme(nullptr_t()), _J(0.0), _radius(0.0) {}
		
	FEM(std::shared_ptr<ISpaceMesh> mesh,
		std::shared_ptr<const function2D> right_side,
		std::shared_ptr<const std::vector<function2D>> boundary_conditions_I,
		std::shared_ptr<const std::vector<function2D>> boundary_conditions_II,
		std::shared_ptr<const std::vector<function2D>> boundary_conditions_III,
		std::shared_ptr<ITimeScheme> time_scheme,
		std::shared_ptr<const function2D> initial_conditions,
		std::shared_ptr<TimeMesh> times) : _mesh(mesh), _right_side(right_side),
			_boundary_conditions_I(boundary_conditions_I), _boundary_conditions_II(boundary_conditions_II),
			_boundary_conditions_III(boundary_conditions_III), _time_scheme(time_scheme), _initial_conditions(initial_conditions), _time_mesh(times),
	 _J(0.0), _radius(0.0) { }
		
	FEM(std::shared_ptr<ISpaceMesh> mesh,
		const double& J,
		const double& radius,
		std::shared_ptr<const function2D> right_side,
		std::shared_ptr<const std::vector<function2D>> boundary_conditions_I,
		std::shared_ptr<const std::vector<function2D>> boundary_conditions_II,
		std::shared_ptr<const std::vector<function2D>> boundary_conditions_III,
		std::shared_ptr<ITimeScheme> time_scheme,
		std::shared_ptr<const function2D> initial_conditions,
		std::shared_ptr<TimeMesh> times) : _mesh(mesh), _right_side(right_side),
			_boundary_conditions_I(boundary_conditions_I), _boundary_conditions_II(boundary_conditions_II),
			_boundary_conditions_III(boundary_conditions_III), _time_scheme(time_scheme), _initial_conditions(initial_conditions), _time_mesh(times),
		_J(J), _radius(radius) { }

	void solve_parabolic() override;
	void solve_elliptical() override;

	void generate_matrix_G(const SparseMatrix&, SparseMatrix&);
	void generate_matrix_M(const SparseMatrix&, SparseMatrix&);
	void generate_matrix_Mrr(const SparseMatrix&, SparseMatrix&);
	void generate_vector(const double&, Vector&);
	void generate_vector(Vector&);

	void commit_boundary_conditions(SparseMatrix& M, Vector& v, const double& t) override;
public:

	~FEM() {}

	static auto create(const std::shared_ptr<ISpaceMesh>& mesh,
					   std::shared_ptr<const function2D> right_side,
					   std::shared_ptr<const std::vector<function2D>> boundary_conditions_I,
					   std::shared_ptr<const std::vector<function2D>> boundary_conditions_II,
					   std::shared_ptr<const std::vector<function2D>> boundary_conditions_III,
					   std::shared_ptr<ITimeScheme> time_scheme = nullptr_t(),
					   std::shared_ptr<const function2D> initial_condition = nullptr_t(),
					   std::shared_ptr<TimeMesh> times = nullptr_t()) -> NUMERICAL_SOLVERS_API FEM {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			if (!mesh) throw std::exception("Mesh isn't defined here.");
			if (!right_side) throw std::exception("Right side isn't defined here.");
			if (!boundary_conditions_I || boundary_conditions_I->size() == 0) throw std::exception("Bad I boundary conditions.");
			return FEM(mesh, right_side, boundary_conditions_I, 
					   boundary_conditions_II, boundary_conditions_III, 
					   time_scheme, initial_condition, times);
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Something went wrong during FEM object creation: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty object");
			return FEM();
		}
	}

	static auto create(const std::shared_ptr<ISpaceMesh>& mesh,
					   const double& J,
					   const double& radius,
					   std::shared_ptr<const function2D> right_side,
					   std::shared_ptr<const std::vector<function2D>> boundary_conditions_I,
					   std::shared_ptr<const std::vector<function2D>> boundary_conditions_II,
					   std::shared_ptr<const std::vector<function2D>> boundary_conditions_III,
					   std::shared_ptr<ITimeScheme> time_scheme = nullptr_t(),
					   std::shared_ptr<const function2D> initial_condition = nullptr_t(),
					   std::shared_ptr<TimeMesh> times = nullptr_t()) -> NUMERICAL_SOLVERS_API FEM {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			if (!mesh) throw std::exception("Mesh isn't defined here.");
			//if (!right_side) throw std::exception("Right side isn't defined here.");
			if (!boundary_conditions_I || boundary_conditions_I->size() == 0) throw std::exception("Bad I boundary conditions.");
			return FEM(mesh, J, radius, right_side, boundary_conditions_I, 
					   boundary_conditions_II, boundary_conditions_III, 
					   time_scheme, initial_condition, times);
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Something went wrong during FEM object creation: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty object");
			return FEM();
		}
	}
	
	inline void set_solver(std::shared_ptr<ISparseMatrixSolver> solver) override { _solver = solver; }
	inline void set_time_scheme(std::shared_ptr<ITimeScheme> time_scheme) override { _time_scheme = time_scheme; }
	void solve() override;
	auto get_solution() const -> const std::vector<Vector>& override;

	inline auto get_space_mesh() const -> std::shared_ptr<ISpaceMesh> override { return _mesh; }
	inline auto get_time_mesh() const -> std::shared_ptr<TimeMesh> override { return _time_mesh; }

	void set_right_side(std::variant<function2D, function3D>) {
		throw std::exception("Not implemented.");
	}

	void set_right_side(std::shared_ptr<IEquationRightSide>) override {
		throw std::exception("Not implemented.");
	}
};