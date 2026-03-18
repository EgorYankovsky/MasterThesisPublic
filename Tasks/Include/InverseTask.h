#pragma once

#include "TasksImport.h"
#include "Include/TasksBuffers.h"
#include "Include/ViewModels.h"
#include "Include/DirectTask.h"

class TASKS_API InverseTask {
private:
	InverseTaskBuffer _task_buffer;

	std::shared_ptr<DirectTask> _synthetic_solution;
	std::shared_ptr<DirectTask> _solution;

	std::vector<receiver> _receivers;

	std::vector<std::vector<std::array<double, 4>>> _synthetic_measures;
	std::vector<std::array<double, 4>> _measures;

public:
	InverseTask(const InverseTaskVM&
			  , const ReceiversVM&);
	~InverseTask() {};

	void generate_synthetic(const DirectTaskVM& direct_task_VM
						  , const EntireFieldVM& entiire_field_synthetic_VM
						  , const std::vector<CurvedAnomalyFieldVM>& anomaly_synthetic_VMs
						  , const TimeMeshVM& time_VM
						  , const ReceiversVM& receivers_VM);

	inline auto synthetic_measures() -> const std::vector<std::vector<std::array<double, 4>>>& { return _synthetic_measures; }

	void solve(const DirectTaskVM&
			 , const EntireFieldVM&
			 , const std::vector<CurvedAnomalyFieldVM>&
			 , const TimeMeshVM&
			 , const ReceiversVM&);
};