#include "pch.h"
#include "Include/DirectTask.h"

void 
DirectTask::solve() {
	decltype(auto) slvr = std::make_shared<PardisoSolver>();
	_entire_field->set_solver(slvr);
	_entire_field->solve();
	return;
	for (const auto& anom : _anomaly_fields) {
		anom->set_solver(slvr);
		anom->solve();
	}
}

auto 
DirectTask::get_measures() -> std::vector<std::vector<std::array<double, 5>>> {

	decltype(auto) times = _entire_field->get_time_mesh()->times();
	std::vector<std::vector<std::array<double, 5>>> _synthetic_measures(times.size());
	for (size_t i(0); i < times.size(); ++i) {
		_synthetic_measures[i].resize(_receivers.size());
		size_t j(0);
		for (const auto& receiver : _receivers) {
			decltype(auto) emf = get_EMF_at(receiver, times[i]);
			//decltype(auto) emf = get_A_at(receiver[0], receiver[1], 0.0, times[i]);
			//decltype(auto) emf = get_E_at(receiver[0], receiver[1], 0.0, times[i]);
			_synthetic_measures[i][j][0] = times[i];
			_synthetic_measures[i][j][1] = emf[0];
			_synthetic_measures[i][j][2] = emf[1];
			_synthetic_measures[i][j][3] = emf[2];
			_synthetic_measures[i][j][4] = sqrt(emf[0] * emf[0] + emf[1] * emf[1] + emf[2] * emf[2]);
			j++;
		}
	}
	return _synthetic_measures;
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
	decltype(auto) EMF = EMF::create(std::make_shared<std::vector<Vector>>(_entire_field->get_solution()),
								    _entire_field->get_space_mesh(),
								    _entire_field->get_time_mesh());
	decltype(auto) ans = EMF.get_at(rec[0], rec[1], 0.0, rec[2], t);
	return ans;
}