#pragma once

#include "..\FEM\FEM2D.h"
#include "..\FEM\FEM3D.h"
#include "..\Mesh\Meshes\GeneralMeshesHeader.h"
#include "..\IO\InputBuffer\GeneralBufferHeader.h"
#include "..\Mesh\Builder\GeneralBuilderHeader.h"
#include "..\IO\Writer\MeshWriter.h"


class DirectTask {
private:
	EquationType _equation_type;
	TimeScheme _time_scheme;
	uint16_t _time_basis;

	FEM2D* _fem2D = nullptr_t();
	CylindricalMesh _mesh2D;

	std::vector<FEM3D>* _fem3D = nullptr_t();
	std::vector<CartesianMesh> _mesh3D;

	TimeMesh _time_mesh;

	std::vector<Receiver>* _receivers = nullptr_t();

public:

	static double_t electric_current_density;
	static double_t induction_loop_radius;

	void build_axisymmetric_mesh(AreaBuffer2D& area_buffer, EquationInfoBuffer& info_buffer);
	void build_anomalous_mesh(std::vector<AreaBuffer3D>& anomalies, EquationInfoBuffer& info_buffer);
	void build_time_mesh(TimeBuffer& time_buff, EquationInfoBuffer& info_buffer);
	
	void calculate_axisymmetric_field(ISolver* solver);
	void calculate_anomalous_fields(ISolver* solver);

	void measure_electromagnetic_field();

	DirectTask(EquationType equation_type, TimeScheme time_scheme, uint16_t time_basis, std::vector<Receiver>* receivers,
		double_t electric_current_density, double_t induction_loop_radius) : _equation_type(equation_type), _time_scheme(time_scheme), 
		_time_basis(time_basis), _receivers(receivers) {
		this->electric_current_density = electric_current_density;
		this->induction_loop_radius = induction_loop_radius;
	};
	~DirectTask() {};
};