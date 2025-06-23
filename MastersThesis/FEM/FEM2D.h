#pragma once

#include <string>
#include <set>
#include <unordered_set>

#include "..\Mesh\Meshes\CylindricalMesh.h"
#include "..\Mesh\Meshes\TimeMesh.h"
#include "..\ParametersHeader.h"
#include "..\Logger\FileLogger.h"
#include "..\Mathematical objects\GlobalMatrix.h"
#include "..\Mathematical objects\GlobalVector.h"
#include "..\Solver\Solvers.h"
#include "..\TimeScheme\GeneralTimeSchemeHeader.h"
#include "..\Functions\BasisFunctions.h"
#include "..\IO\Writer\SolutionWriter.h"

class FEM2D {
private:
	static const std::string _output_path;

	EquationType _equation_type;
	CylindricalMesh* _mesh2D;
	TimeMesh* _time_mesh;
	ITimeScheme* _time_scheme = nullptr_t();

	std::vector<GlobalVector> _solutions;
	std::vector<GlobalVector> _A;
	std::vector<GlobalVector> _E;
	std::vector<GlobalVector> _EMF;
	std::vector<GlobalVector> _B;
	std::vector<GlobalVector> _H;

	ISolver* _solver = nullptr_t();

	void solve_parabolic(double_t induction_loop_radius, double_t electric_current_density);
	void solve_elliptical(double_t induction_loop_radius, double_t electric_current_density, double_t time = 0.0);

	void commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time = 0.0);

	// Best with implicit time scheme.
	void calculate_intensity_of_electromagnetic_1();
	void calculate_intensity_of_electromagnetic_2();
	void calculate_intensity_of_electromagnetic_3();

public:

	FEM2D() { _mesh2D = nullptr_t(); _time_mesh = nullptr_t(); _equation_type = EquationType::NotStated; };
	FEM2D(CylindricalMesh* mesh, EquationType equation_type) : _mesh2D(mesh), _equation_type(equation_type) { 
		_time_mesh = nullptr_t();
	};
	FEM2D(CylindricalMesh* mesh2D, TimeMesh* time_mesh, EquationType equation_type, TimeScheme time_sceme, int16_t time_basis) { 
		this->_mesh2D = mesh2D; 
		this->_time_mesh = time_mesh; 
		_equation_type = equation_type;
		if (time_sceme == TimeScheme::Explicit) _time_scheme = new ExplicitScheme(time_basis);
		else if (time_sceme == TimeScheme::Implicit) _time_scheme = new ImplicitScheme(time_basis);
		else if (time_sceme == TimeScheme::Krank_Nicholson) _time_scheme = new Krank_NicholsonScheme(time_basis);
	}
	~FEM2D() { };

	
	inline void set_solver(ISolver* solver) { _solver = solver; };
	void solve(double_t induction_loop_radius, double_t electric_current_density);
	
	void calculate_intensity_of_electromagnetic_field();
	void calculate_intensity_of_electromagnetic_field(uint16_t time_basis);

	void write_answer() { SolutionWriter::write_2D(&_solutions); }
	void console_write_answer();
	void write_test_output_at_every_time(double_t r, double_t z);

	inline std::vector<GlobalVector> get_solution() const { return _solutions; }

	double_t get_soluton_at(double_t r, double_t z, double_t t);
	[[deprecated]]double_t get_A_at(double_t r, double_t z, double_t t);
	[[deprecated]]double_t get_E_at(double_t r, double_t z, double_t t);
	[[deprecated]]double_t get_E_at(double_t r, double_t z, size_t index_t);
	[[deprecated]]double_t get_EMF_at(double_t r, double_t z, double_t t);
	[[deprecated]]double_t get_B_at(double_t r, double_t z, double_t t);
	[[deprecated]]double_t get_H_at(double_t r, double_t z, double_t t);
	[[deprecated]]double_t get_sigma_at(double_t r, double_t z);

	friend std::pair<size_t, size_t> get_indexes(const std::vector<double_t>& points, double_t value);

	friend class GlobalVector;
};