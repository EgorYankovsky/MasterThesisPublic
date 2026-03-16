#include "pch.h"
#include "Include/InverseTask.h"

InverseTask::InverseTask(const InverseTaskVM& task_VM) {
	decltype(auto) log = std::make_unique<ConsoleLogger>();
	decltype(auto) task_type = task_VM.task_type();
	InverseTaskType tt;
	if (task_type == "physics")	tt = InverseTaskType::Physical;
	else if (task_type == "geometry") tt = InverseTaskType::Geometry;
	else {
		log->write_warning_message("Unexpected inverse task type. By default set as geometry.");
		tt = InverseTaskType::Geometry;
	}

	_task_buffer = InverseTaskBuffer::create(tt, task_VM.physical_parameter(), task_VM.geometric_parameters());
}

void InverseTask::solve(const DirectTaskVM& direct_task_VM
					  , const EntireFieldVM& entiire_field_synthetic_VM
					  , const CurvedAnomalyFieldVM& anomaly_synthetic_VM
					  , const TimeMeshVM& time_VM
					  , const ReceiversVM& receivers_VM
					  , const CurvedAnomalyFieldVM& anomaly_initial_VM) {

}
