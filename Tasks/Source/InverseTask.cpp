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

	_synthetic_solution->solve();

	decltype(auto) times = time_VM.t();
	_synthetic_measures.resize(times.size());
	for (size_t i(0); i < times.size(); ++i) {
		_synthetic_measures[i].resize(_receivers.size());
		size_t j(0);
		for (const auto& receiver : _receivers) {
			decltype(auto) emf = _synthetic_solution->get_EMF_at(receiver, times[i]);
			_synthetic_measures[i][j][0] = emf[0];
			_synthetic_measures[i][j][1] = emf[1];
			_synthetic_measures[i][j][2] = emf[2];
			_synthetic_measures[i][j][3] = sqrt(emf[0]* emf[0] + emf[1] * emf[1] + emf[2] * emf[2]);
			j++;
		}
	}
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