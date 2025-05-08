#pragma once

#include <string>

#include "..\Mesh\Meshes\CylindricalMesh.h"
#include "..\Mesh\Meshes\TimeMesh.h"
#include "..\ParametersHeader.h"
#include "..\Logger\FileLogger.h"
#include "..\Mathematical objects\GlobalMatrix.h"
#include "..\Mathematical objects\GlobalVector.h"

class FEM2D {
private:
	static const std::string _output_path;

	EquationType _equation_type;
	CylindricalMesh* _mesh2D;
	TimeMesh* _time_mesh;

	GlobalMatrix* A;
	GlobalVector* b;

	void solve_parabolic();
	void solve_elliptical();

public:
	FEM2D() { _mesh2D = nullptr_t(); _time_mesh = nullptr_t(); _equation_type = EquationType::NotStated; A = nullptr_t(); b = nullptr_t(); };
	FEM2D(CylindricalMesh* mesh, EquationType equation_type) : _mesh2D(mesh), _equation_type(equation_type) { 
		_time_mesh = nullptr_t();
		A = nullptr_t();
		b = nullptr_t();
	};
	FEM2D(CylindricalMesh* mesh2D, TimeMesh* time_mesh, EquationType equation_type) { 
		this->_mesh2D = mesh2D; 
		this->_time_mesh = time_mesh; 
		_equation_type = equation_type;
		A = nullptr_t();
		b = nullptr_t();
	}
	~FEM2D() { delete A, b, _mesh2D, _time_mesh; };

	void solve();
	void write_answer();
};