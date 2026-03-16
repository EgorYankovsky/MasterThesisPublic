#pragma once

#include <FiniteMethods.h>
#include "Include/ViewModels.h"
#include "Include/TasksBuffers.h"
#include "TasksImport.h"


class TASKS_API DirectTask {
private:
	std::shared_ptr<INumericalMethod> _entire_field;
	std::vector<std::shared_ptr<INumericalMethod>> _anomaly_fields;

	std::vector<receiver> _receivers;
public:
	
	static auto create(const DirectTaskVM& direct_task_VM
					 , const EntireFieldVM& entire_field_synthetic_VM
					 , const CurvedAnomalyFieldVM& anomaly_synthetic_VM
					 , const TimeMeshVM& time_VM
					 , const ReceiversVM& receivers_VM
					 , const CurvedAnomalyFieldVM& anomaly_initial_VM) -> DirectTask {
		decltype(auto) log = std::make_unique<ConsoleLogger>();

		std::vector<field2D> fields{};
		decltype(auto) fieldsVM = entire_field_synthetic_VM.areas();
		
		for (const auto& field : fieldsVM) {
			const auto [indexes, mu, gamma, sigma] = field;
			fields.push_back({ indexes, std::array<double, 3> {mu, gamma, sigma }});
		}

		SimpleCylindrical2DBuffer entire_buffer(entire_field_synthetic_VM.r(), entire_field_synthetic_VM.delims_r(),
												entire_field_synthetic_VM.z(), entire_field_synthetic_VM.delims_z(),
												entire_field_synthetic_VM.areas_amount(), fields,
												entire_field_synthetic_VM.borders_amount(), entire_field_synthetic_VM.borders());

		decltype(auto) entire_mesh_generator = SimpleCylindrical2DMeshGenerator(entire_buffer);
		decltype(auto) entire_mesh = entire_mesh_generator.generate();

		
		
		//DirectTask task;
		//task._receivers = {}; task._receivers.resize(receivers_info.receivers_amount()); 
		//std::copy(receivers_info.receivers().begin(), receivers_info.receivers().end(), task._receivers.begin());
		//task._anomaly_fields = {}; task._anomaly_fields.resize(direct_task_info.amount_of_additional_layers());
		//
		//
		//// Entire field numerical solver generation.
		//decltype(auto) entire_field_mesh_buffer = IO::read_cylindrical_mesh();
		//decltype(auto) entire_field_mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(entire_field_mesh_buffer);
		//decltype(auto) entire_field_mesh = entire_field_mesh_generator->generate();
		//
		//
		return DirectTask();
	};

	void solve();

	auto get_A_at(const double&
				, const double&
				, const double&
				, const double&) const -> vector3D { throw std::exception("Not implemented"); }

	auto get_A_at(const double&
				, const double&
				, const double&
				, const size_t&) const -> vector3D { throw std::exception("Not implemented"); }

	auto get_E_at(const double&
				, const double&
				, const double&
				, const double&) const -> vector3D { throw std::exception("Not implemented"); }

	auto get_E_at(const double&
				, const double&
				, const double&
				, const size_t&) const -> vector3D { throw std::exception("Not implemented"); }

	auto get_EMF_at(const double&
				  , const double&
				  , const double&
				  , const double&) const -> vector3D{ throw std::exception("Not implemented"); }

	auto get_EMF_at(const double&
				  , const double&
				  , const double&
				  , const size_t&) const -> vector3D { throw std::exception("Not implemented"); }

};