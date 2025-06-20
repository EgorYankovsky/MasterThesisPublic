#pragma once

#include "DirectTask.h"
//#include "..\Logger\LoggersHeader.h"
#include "..\MainHeader.h"

class InverseTask {
private:
	InverseTaskType _task_type = InverseTaskType::NotDeclared;
	std::unique_ptr<DirectTask> _direct_task_solver_synthetic = nullptr_t();
	std::unique_ptr<DirectTask> _direct_task_solver_current = nullptr_t();


public:
	inline void set_direct_solver(std::unique_ptr<DirectTask> direct_task_solver) { _direct_task_solver_synthetic = std::move(direct_task_solver); }
	void prepare_default_direct_task_solver();
	void generate_synthetic_data(const DirectTaskInfoBuffer& direct_info, const TimeBuffer& time_info, const AreaBuffer2D& area_info,
								 const std::vector<AreaBuffer3D> anomalies_info, const std::vector<Receiver> receivers);

	InverseTask() { };
	InverseTask(const InverseTaskType& task_type) : _task_type(task_type) {};
	~InverseTask() {};
};