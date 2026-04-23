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

	std::vector<std::vector<std::array<double, 5>>> _total_synthetic_measures;
	std::vector<std::vector<std::array<double, 5>>> _entire_field_synthetic_measures;
	std::vector<std::vector<std::array<double, 5>>> _anomaly_field_synthetic_measures;
	
	std::vector<std::vector<std::array<double, 5>>> _total_measures;
	std::vector<std::vector<std::array<double, 5>>> _entire_field_measures;
	std::vector<std::vector<std::array<double, 5>>> _anomaly_field_measures;

public:
	InverseTask(const InverseTaskVM&
			  , const ReceiversVM&);
	~InverseTask() {};

	void generate_synthetic(const DirectTaskVM& direct_task_VM
						  , const EntireFieldVM& entiire_field_synthetic_VM
						  , const std::vector<CurvedAnomalyFieldVM>& anomaly_synthetic_VMs
						  , const TimeMeshVM& time_VM
						  , const ReceiversVM& receivers_VM);

	inline auto total_synthetic_measures() -> const std::vector<std::vector<std::array<double, 5>>>& { return _total_synthetic_measures; }
	inline auto entire_field_synthetic_measures() -> const std::vector<std::vector<std::array<double, 5>>>& { return _entire_field_synthetic_measures; }
	inline auto anomaly_field_synthetic_measures(/*anomaly index here*/) -> const std::vector<std::vector<std::array<double, 5>>>& { return _anomaly_field_synthetic_measures; }

	void solve(const DirectTaskVM&
			 , const EntireFieldVM&
			 , const std::vector<CurvedAnomalyFieldVM>&
			 , const TimeMeshVM&
			 , const ReceiversVM&);
};