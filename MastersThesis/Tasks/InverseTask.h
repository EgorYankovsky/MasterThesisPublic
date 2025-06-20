#pragma once

#include "DirectTask.h"
//#include "..\Logger\LoggersHeader.h"
#include "..\MainHeader.h"

class InverseTask {
private:
	InverseTaskType _task_type = InverseTaskType::NotDeclared;
	std::unique_ptr<DirectTask> _direct_task_solver = nullptr_t();

public:
	inline void set_direct_solver(std::unique_ptr<DirectTask> direct_task_solver) { _direct_task_solver = std::move(direct_task_solver); }
	void prepare_default_direct_task_solver();
	void generate_synthetic_data();

	InverseTask() { };
	InverseTask(InverseTaskType task_type) : _task_type(task_type) {}
	~InverseTask() {};
};