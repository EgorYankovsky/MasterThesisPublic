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

class FEM3D {
private:
	static const std::string _output_path;

	EquationType _equation_type;
	CartesianMesh* _mesh3D;
	TimeMesh* _time_mesh;
	ITimeScheme* _time_scheme = nullptr_t();

	//std::vector<std::vector<GlobalVector>> _solutions;

	ISolver* _solver = nullptr_t();

	std::vector<GlobalVector> _A{};
	std::vector<GlobalVector> _E{};
	std::vector<GlobalVector> _EMF{};
	std::vector<GlobalVector> _B{};
	std::vector<GlobalVector> _H{};

	void solve_parabolic();
	void solve_elliptical(double_t time = 0.0);

	void commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time = 0.0);

	// Best with implicit time scheme.
	[[deprecated]]void calculate_intensity_of_electromagnetic_1();
	[[deprecated]]void calculate_intensity_of_electromagnetic_2();
	[[deprecated]]void calculate_intensity_of_electromagnetic_3();

public:
	FEM3D() { _mesh3D = nullptr_t(); _time_mesh = nullptr_t(); _equation_type = EquationType::NotStated; };
	FEM3D(CartesianMesh* mesh, EquationType equation_type) : _mesh3D(mesh), _equation_type(equation_type) { 
		_time_mesh = nullptr_t();
	};
	FEM3D(CartesianMesh* mesh3D, TimeMesh* time_mesh, EquationType equation_type, TimeScheme time_sceme, int16_t time_basis) {
		this->_mesh3D = mesh3D; 
		this->_time_mesh = time_mesh; 
		_equation_type = equation_type;
		if (time_sceme == TimeScheme::Explicit) _time_scheme = new ExplicitScheme(time_basis);
		else if (time_sceme == TimeScheme::Implicit) _time_scheme = new ImplicitScheme(time_basis);
		else if (time_sceme == TimeScheme::Krank_Nicholson) _time_scheme = new Krank_NicholsonScheme(time_basis);
	}
	~FEM3D() { };

	std::vector<GlobalVector> _solutions;


	inline void set_solver(ISolver* solver) { _solver = solver; };
	void solve();
	void write_answer();
	void write_test_output_at_every_time(double_t x, double_t y, double_t z);

	inline void add_solution(GlobalVector& q) { _solutions.push_back(q); }

	void calculate_intensity_of_electromagnetic_field();
	void calculate_intensity_of_electromagnetic_field(uint16_t time_basis);

	inline std::vector<GlobalVector> get_solution() const { return _solutions; }

	vector3D get_soluton_at(double_t x, double_t y, double_t z, double_t t);
	vector3D get_A_at(double_t x, double_t y, double_t z, double_t t);
	//vector3D get_E_at(double_t x, double_t y, double_t z, double_t t);
	vector3D get_EMF_at(double_t x, double_t y, double_t z, double_t t);
	[[maybe_unused]] vector3D get_B_at(double_t x, double_t y, double_t z, double_t t);
	[[maybe_unused]] vector3D get_H_at(double_t x, double_t y, double_t z, double_t t);
	double_t get_sigma_at(double_t x, double_t y, double_t z);

	void measure_intensity_of_anomalious_field(const std::vector<Receiver>& receivers, TimeMesh* time_mesh);

	friend std::pair<size_t, size_t> get_indexes(const std::vector<double_t>& points, double_t value);

	friend class GlobalVector;
};