#pragma once

#include <variant>

#include "..\FEM\FEM2D.h"
#include "..\FEM\FEM3D.h"
#include "..\Mesh\Meshes\GeneralMeshesHeader.h"
#include "..\IO\InputBuffer\GeneralBufferHeader.h"
#include "..\Mesh\Builder\GeneralBuilderHeader.h"
#include "..\IO\Writer\MeshWriter.h"
#include "..\IO\Writer\MeasureWriter.h"

class LocalVector3D;

class DirectTask {
private:
	EquationType _equation_type;
	TimeScheme _time_scheme;
	uint16_t _time_basis;

	// Axisymmetric data.
	FEM2D* _fem2D = nullptr_t();
	CylindricalMesh _mesh2D;
	std::vector<GlobalVector> _A_2D;
	std::vector<GlobalVector> _E_2D;
	std::vector<GlobalVector> _EMF_2D;	// ?
	std::vector<GlobalVector> _B_2D;	// ?
	std::vector<GlobalVector> _H_2D;	// ?
	
	// Anomalous data.
	std::vector<FEM3D>* _fem3D = nullptr_t();
	std::vector<CartesianMesh> _mesh3D;
	std::vector<std::vector<GlobalVector>> _A_3D;
	std::vector<std::vector<GlobalVector>> _E_3D;
	std::vector<std::vector<GlobalVector>> _EMF_3D;	// ?
	std::vector<std::vector<GlobalVector>> _B_3D;	// ?
	std::vector<std::vector<GlobalVector>> _H_3D;	// ?

	TimeMesh _time_mesh;

	std::vector<Receiver>* _receivers = nullptr_t();

	std::vector<std::vector<double_t>> _indications_of_intensity_of_electromagnetic_field;
	std::vector<std::vector<double_t>> _indications_of_EMF_of_electromagnetic_field;

	const double_t _pi = 3.141592653589793;

	void calculate_intensity_of_electromagnetic(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E);
	void calculate_intensity_of_electromagnetic_1(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E);
	void calculate_intensity_of_electromagnetic_2(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E);
	void calculate_intensity_of_electromagnetic_3(const std::vector<GlobalVector>& A, std::vector<GlobalVector>& E);

public:
	vector3D get_A_at_axisymmetric(double_t x, double_t y, double_t z, double_t t);
	vector3D get_E_at_axisymmetric(double_t x, double_t y, double_t z, double_t t);
	vector3D get_EMF_at_axisymmetric(double_t x, double_t y, double_t z, double_t t);
	vector3D get_A_at_anomalous_with_index(double_t x, double_t y, double_t z, double_t t, size_t i);
	vector3D get_E_at_anomalous_with_index(double_t x, double_t y, double_t z, double_t t, size_t i);
	vector3D get_EMF_at_anomalous_with_index(double_t x, double_t y, double_t z, double_t t, size_t i);

	static double_t electric_current_density;
	static double_t induction_loop_radius;
	
	[[deprecated]] static std::variant<double_t, vector3D> get_A_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector = false);
	[[deprecated]] static std::variant<double_t, vector3D> get_E_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector = false);
	
	vector3D get_A(double_t x, double_t y, double_t z, double_t t);
	vector3D get_E(double_t x, double_t y, double_t z, double_t t);
	vector3D get_EMF(double_t x, double_t y, double_t z, double_t t);
	vector3D get_A(double_t x, double_t y, double_t z, size_t index_t);
	vector3D get_E(double_t x, double_t y, double_t z, size_t index_t);
	vector3D get_EMF(double_t x, double_t y, double_t z, size_t index_t);

	static DirectTask* self_instance;
	inline static vector3D static_get_E(double_t x, double_t y, double_t z, double_t t) { return self_instance->get_E(x, y, z, t); };
	inline void update_instance() { self_instance = this; }; // OMG, will it work?
	//static FEM2D* fem2d_instance;
	//static std::vector<FEM3D>* fems3d_instances;

	static std::pair<double_t, bool> select_previous_sigma_at(double_t x, double_t y, double_t z);

	void build_axisymmetric_mesh(const AreaBuffer2D& area_buffer, const DirectTaskInfoBuffer& info_buffer);
	void build_anomalous_mesh(const AreaBuffer3D& anomaly, const DirectTaskInfoBuffer& info_buffer, size_t anomaly_num);
	void build_time_mesh(const TimeBuffer& time_buff, const DirectTaskInfoBuffer& info_buffer);
	
	void calculate_axisymmetric_field(ISolver* solver);
	void calculate_anomalous_field(ISolver* solver, size_t task_number);

	void measure_potential_of_electromagnetic_field(); // A. 
	void measure_intensity_of_electromagnetic_field(); // E.
	void measure_EMF_of_electromagnetic_field(); // ÝÄÑ.

	inline void set_axisymmetric_A() { _A_2D = _fem2D->get_solution(); }
	inline void add_anomalous_A(size_t i) { _A_3D.push_back(_fem3D->at(i).get_solution()); }

	inline std::vector<std::vector<double_t>> 
	get_indications_of_intensity_of_electromagnetic_field() const { return _indications_of_intensity_of_electromagnetic_field; }

	inline std::vector<std::vector<double_t>>
	get_indications_of_EMF_of_electromagnetic_field() const { return _indications_of_EMF_of_electromagnetic_field; }

	void write_last_anomaly_measures();

	DirectTask() {};
	DirectTask(EquationType equation_type, TimeScheme time_scheme, uint16_t time_basis, std::vector<Receiver>* receivers,
		double_t electric_current_density, double_t induction_loop_radius) : _equation_type(equation_type), _time_scheme(time_scheme), 
		_time_basis(time_basis), _receivers(receivers) {
		this->electric_current_density = electric_current_density;
		this->induction_loop_radius = induction_loop_radius;
	};
	~DirectTask() {};

	friend class LocalVector3D;
};