#include "pch.h"
#include "Include/DirectTask.h"

void 
DirectTask::solve() {
	decltype(auto) slvr = std::make_shared<PardisoSolver>();
	_entire_field->set_solver(slvr);
	return;
	for (const auto& anom : _anomaly_fields) {
		anom->set_solver(slvr);
		anom->solve();
	}
}

auto DirectTask::get_A_at(const double& x
						, const double& y
						, const double& z
						, const double& t) const -> vector3D {
	decltype(auto) A = Potential::create(std::make_shared<std::vector<Vector>>(_entire_field->get_solution()),
										 _entire_field->get_space_mesh(),
										 _entire_field->get_time_mesh());
	decltype(auto) ans = A.get_at(x, y, z, t);
	return ans;
}

auto DirectTask::get_E_at(const double& x
						, const double& y
						, const double& z
						, const double& t) const -> vector3D {
	decltype(auto) E = ElectricField::create(std::make_shared<std::vector<Vector>>(_entire_field->get_solution()),
										     _entire_field->get_space_mesh(),
										     _entire_field->get_time_mesh());
	decltype(auto) ans = E.get_at(x, y, z, t);
	return ans;
}

auto DirectTask::get_EMF_at(const receiver& rec
						  , const double& t) const -> vector3D {
	decltype(auto) EMF = ElectricField::create(std::make_shared<std::vector<Vector>>(_entire_field->get_solution()),
											  _entire_field->get_space_mesh(),
											  _entire_field->get_time_mesh());
	decltype(auto) ans = EMF.get_at(rec[0], rec[1], 0.0, rec[2], t);
	return ans;
}