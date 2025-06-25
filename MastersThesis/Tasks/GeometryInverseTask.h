#pragma once

#include "DirectTask.h"
#include "..\MainHeader.h"
#include "..\Mathematical objects\Matrix.h"
#include "..\Mathematical objects\Vector.h"

class GeometryInverseTask {
private:
	InverseTaskType _task_type = InverseTaskType::NotDeclared;
	std::vector<double_t> _physical_parameters;
	std::vector<double_t> _geometric_parameters;

	std::shared_ptr<DirectTask> _direct_task_solver_synthetic = nullptr_t();
	std::shared_ptr<DirectTask> _direct_task_solver_first = nullptr_t();
	std::shared_ptr<DirectTask> _direct_task_solver_current = nullptr_t();

	Matrix* matrix = nullptr_t();
	Vector* vector = nullptr_t();

public:
	inline void set_direct_solver(std::unique_ptr<DirectTask> direct_task_solver) { _direct_task_solver_synthetic = std::move(direct_task_solver); }
	void prepare_default_direct_task_solver();
	void generate_synthetic_data(const DirectTaskInfoBuffer& direct_info, const TimeBuffer& time_info, const AreaBuffer2D& area_info,
								 const std::vector<AreaBuffer3D> anomalies_info, const std::vector<Receiver> receivers);
	
	void prepare_direct_data(AreaBuffer3D& anomaly); // Extra maximal bad method.
	void solve(AreaBuffer3D& anomaly, const DirectTaskInfoBuffer& dtib, const double_t accuracy = 1e-8);
	void generate_SLAE(const std::vector<Receiver>& receivers, const Vector& deltB);
	GeometryInverseTask() { };
	GeometryInverseTask(const InverseTaskType& task_type, const std::vector<double_t>& physical_parameters, const std::vector<double_t>& geometric_parameters) 
		: _task_type(task_type), _physical_parameters(physical_parameters), _geometric_parameters(geometric_parameters) {};
	~GeometryInverseTask() { delete matrix; delete vector; };
};