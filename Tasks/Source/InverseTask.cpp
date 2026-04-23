#include "pch.h"
#include "Include/InverseTask.h"

void 
InverseTask::generate_synthetic(const DirectTaskVM& direct_task_VM
							  , const EntireFieldVM& entiire_field_synthetic_VM
							  , const std::vector<CurvedAnomalyFieldVM>& anomaly_synthetic_VMs
							  , const TimeMeshVM& time_VM
							  , const ReceiversVM& receivers_VM) {
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	_synthetic_solution = std::make_shared<DirectTask>(DirectTask::create(
		direct_task_VM,
		entiire_field_synthetic_VM, 
		anomaly_synthetic_VMs, 
		time_VM, 
		receivers_VM, 
		slvr));
	auto syn_start = std::chrono::high_resolution_clock::now();
	_synthetic_solution->solve();
	auto syn_end = std::chrono::high_resolution_clock::now();
	auto gen_s_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(syn_end - syn_start).count();
	std::cout << "Generation synthetic time: **" << gen_s_elapsed << "** ms\n";

	_entire_field_synthetic_measures = _synthetic_solution->get_measures();
	_anomaly_field_synthetic_measures = _synthetic_solution->get_anomaly_field_measures();
}


InverseTask::InverseTask(const InverseTaskVM& task_VM
					   , const ReceiversVM& receivers_VM) {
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
	_receivers = receivers_VM.receivers();
}

void InverseTask::solve(const DirectTaskVM& direct_task_VM
					  , const EntireFieldVM& entiire_field_synthetic_VM
					  , const std::vector<CurvedAnomalyFieldVM>& anomaly_synthetic_VM
					  , const TimeMeshVM& time_VM
					  , const ReceiversVM& receivers_VM) {
	if (_synthetic_solution == nullptr) {
		throw std::exception("Can't solve inverse task. Synthetic solution wasn't initialised.");
	}
	throw std::exception("Not implemented");
}