#pragma once

#include <cmath>

#include <FiniteMethods.h>

#include "Include/SolutionInterpreters.h"
#include "Include/ViewModels.h"
#include "Include/TasksBuffers.h"
#include "TasksImport.h"


class TASKS_API DirectTask {
private:
	std::shared_ptr<INumericalMethod> _entire_field;
	std::vector<std::shared_ptr<INumericalMethod>> _anomaly_fields;

	std::vector<receiver> _receivers{};

	auto get_potential_at(const double&
						, const double&
						, const double&
						, const double&) const -> vector3D;

	auto get_potential_entire_field_at(const double&
									 , const double&
									 , const double&
									 , const double&) const -> vector3D;

	auto get_potential_anomaly_field_at(const double&
									  , const double&
									  , const double&
									  , const double&
									  , const size_t&) const -> vector3D;

	auto get_potential_anomaly_fields_at(const double&
									   , const double&
									   , const double&
									   , const double&) const -> vector3D;

	auto get_electric_field_at(const double&
							 , const double&
							 , const double&
							 , const double&) const -> vector3D;

	auto get_electric_field_entire_field_at(const double&
										  , const double&
										  , const double&
										  , const double&) const -> vector3D;

	auto get_electric_field_anomaly_field_at(const double&
										   , const double&
										   , const double&
										   , const double&
										   , const size_t&) const -> vector3D;

	auto get_electric_field_anomaly_fields_at(const double&
											, const double&
											, const double&
											, const double&) const -> vector3D;

	auto get_EMF_at(const receiver&
				  , const double&) const -> vector3D;


	auto get_EMF_entire_field_at(const receiver&
							   , const double&) const -> vector3D;

	auto get_EMF_anomaly_field_at(const receiver&
								, const double&
								, const size_t&) const -> vector3D;

	auto get_EMF_anomaly_fields_at(const receiver&
								 , const double&) const -> vector3D;


	DirectTask(std::shared_ptr<INumericalMethod> entire_field
			 , std::vector<std::shared_ptr<INumericalMethod>> anomaly_fields
			 , const std::vector<receiver>& receivers) :
		_entire_field(entire_field), _anomaly_fields(anomaly_fields),
		_receivers(receivers) { }

public:
	
	static auto create(const DirectTaskVM& direct_task_VM
					 , const EntireFieldVM& entire_field_synthetic_VM
					 , const std::vector<CurvedAnomalyFieldVM>& anomaly_VMs
					 , const TimeMeshVM& time_VM
					 , const ReceiversVM& receivers_VM
					 , std::shared_ptr<ISparseMatrixSolver> slae_solver) -> DirectTask {

		decltype(auto) clog = std::make_unique<ConsoleLogger>();

#pragma region WTF_WhAt_iS_It
		// ! Nothing of this shouldn't be in physics.
		// auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * r * exp(-1.0 * t * t); });
		// auto test_e = std::make_shared<function2D>([](double r, double z, double t) -> double { return -1.0 * ((3.0 + 2.0 * r * r * t) * exp(-1.0 * t * t)); });
		// auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -1.0 * ((3.0 + 2.0 * t) * exp(-1.0 * t * t)); });
		// std::vector<function2D> BI = { ([](double r, double z, double t) -> double { return r * r * exp(-1.0 * t * t); }) };
		// auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * r * exp(-1.0 * t * t); });
		
		//auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * r * exp(-1.0 * t * t); });
		//auto test_e = std::make_shared<function2D>([](double r, double z, double t) -> double { return -1.0 * ((3.0 + 2.0 * r * r * t) * exp(-1.0 * t * t)); });
		//auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -1.0 * ((3.0 + 2.0 * r * r * t) * exp(-1.0 * t * t)); });
		std::vector<function2D> BI = { ([](double r, double z, double t) -> double { return 0.0; }) };
		//auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * r * exp(-1.0 * t * t); });

		auto test_A = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D {
			return vector3D{ y + t * exp(t),
							 z + log(1.0 + t),
							 x - t };
			});
		auto test_E = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D {
			return vector3D{ -1.0 * exp(t) * (1.0 + t),
							 -1.0 / (1.0 + t),
							 1.0 };
			});
		auto right_side_V = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D {
			return vector3D{ y + (2.0 * t + 1.0) * exp(t),
							 z + log(1.0 + t) + 1.0 / (1.0 + t),
							 x - t - 1.0 };
			});
		//std::vector<function3D> vBI = { ([](double x, double y, double z, double t) -> vector3D {
		//	return vector3D{ y + t * exp(t),
		//					 z + log(1.0 + t),
		//					 x - t  };
		//}) };
		std::vector<function3D> vBI = { ([](double x, double y, double z, double t) -> vector3D {
			return vector3D{ 0.0,
							 0.0,
							 0.0  };
		}) };
		auto initial_condition_v = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D {
			return vector3D{ y + t * exp(t),
							 z + log(1.0 + t),
							 x - t };
			});
#pragma endregion

		// Funny fields reconfiguration.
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

		decltype(auto) time_buffer = TimeBuffer::create(time_VM.t(), time_VM.delims_t(), time_VM.time_scheme(), time_VM.time_basis());
		decltype(auto) time_generator = std::make_shared<TimeMeshGenerator>(time_buffer);
		decltype(auto) time_mesh = time_generator->generate();


		// Time scheme must declare automatically.
		decltype(auto) ts = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(time_VM.time_basis()));

		decltype(auto) ef = std::make_shared<FEM>(FEM::create(
			  entire_mesh
			, direct_task_VM.electric_current_density()
			, direct_task_VM.induction_loop_radius()
			, nullptr
			, std::make_shared<std::vector<function2D>>(BI)
			, nullptr_t()
			, nullptr_t()
			, ts
			, nullptr
			, time_mesh));

		std::vector<std::shared_ptr<INumericalMethod>> anoms{};
		for (const auto& anomaly_VM : anomaly_VMs) {
			std::vector<field3D> fields{};
			decltype(auto) anom_fieldsVM = anomaly_VM.areas();
			for (const auto& field : anom_fieldsVM) {
				const auto [indexes, mu, gamma, sigma] = field;
				fields.push_back({ indexes, std::array<double, 3> {mu, gamma, sigma } });
			}

			CurvedCartesian3DBuffer buff(anomaly_VM.lines_x(), anomaly_VM.lines_y(), anomaly_VM.lines_z(),
										 anomaly_VM.points(), anomaly_VM.areas_amount(), fields,
										 anomaly_VM.delims_x(), anomaly_VM.delims_y(), anomaly_VM.delims_z(),
										 anomaly_VM.borders_amount(), anomaly_VM.borders());
			decltype(auto) anomaly_mesh_generator = CurvedCartesian3DMeshGenerator(buff);
			decltype(auto) anom_mesh = anomaly_mesh_generator.generate();


			anoms.push_back(std::make_shared<VectorFEM>(VectorFEM::create(
				anom_mesh
				, nullptr
				, std::make_shared< std::vector<function3D>>(vBI)
				, nullptr_t()
				, nullptr_t()
				, ts
				, initial_condition_v
				, time_mesh
				, entire_mesh)));
		}
		return DirectTask(ef, anoms, receivers_VM.receivers());
	};

	void solve();
	void solve(const EntireFieldVM& entire_field_synthetic_VM
			 , const std::vector<CurvedAnomalyFieldVM>& anomaly_VMs
			 , const TimeMeshVM& time_VM
			 , const ReceiversVM& receivers_VM
			 , std::shared_ptr<ISparseMatrixSolver> slae_solver);

	auto get_measures() -> std::vector<std::vector<std::array<double, 5>>>;
	auto get_entire_field_measures() -> std::vector<std::vector<std::array<double, 5>>>;
	auto get_anomaly_field_measures() -> std::vector<std::vector<std::array<double, 5>>>;
};