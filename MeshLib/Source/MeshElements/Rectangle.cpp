#include "pch.h"
#include "Include/MeshElements/Rectangle.h"

void
MeshElements::Rectangle::generate_local_matrices(const double& r0
								 , const double& hr
								 , const double& hz
								 , const double& d) {
	_mrr1 = { { {(1.0 + d) * (1.0 + d), -d * (1.0 + d)},
			     {      -d * (1.0 + d),         d * d} } };
	for (size_t i(0); i < 2; i++)
		for (size_t j(0); j < 2; j++) {
			_gr[i][j] = ((r0 + 0.5 * hr) / hr) * _g[i][j];
			_mr[i][j] = (hr / 6.0) * (r0 * _m[i][j] + (hr * 0.5) * _m2r[i][j]);
			_gz[i][j] = _g[i][j] / hz;
			_mz[i][j] = (hz / 6.0) * _m[i][j];
			_mrr[i][j] = std::log(1.0 + (1.0 / d)) * _mrr1[i][j] - d * _g[i][j] + 0.5 * _mrr2[i][j];
		}
}

auto
MeshElements::Rectangle::generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	try {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		double r0 = p0->r; double z0 = p0->z; double r1 = p3->r; double z1 = p3->z;
		double hr = r1 - r0; double hz = z1 - z0; double d = r0 / hr;
		generate_local_matrices(r0, hr, hz, d);
		DenseMatrix M(4);
		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				M(i, j) = _gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2];
		//M(i, j) = (1.0 / _mu) * (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]);
		return M;
	}
	catch (const std::runtime_error& rt_ex) {
		lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
		lgr->write_warning_message("Returned empty Matrix");
		return DenseMatrix(4);
	}
}

auto
MeshElements::Rectangle::generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	try {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		double r0 = p0->r; double z0 = p0->z; double r1 = p3->r; double z1 = p3->z;
		double hr = r1 - r0; double hz = z1 - z0; double d = r0 / hr;
		generate_local_matrices(r0, hr, hz, d);
		DenseMatrix M(4);
		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				M(i, j) = _mr[i % 2][j % 2] * _mz[i / 2][j / 2];
		//M(i, j) = _sigma * (_mr[i % 2][j % 2] * _mz[i / 2][j / 2]);
		return M;
	}
	catch (const std::runtime_error& rt_ex) {
		lgr->write_alert_message("Failure at Rectangle::generate_mass_matrix: " + std::string(rt_ex.what()));
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in Rectangle::generate_mass_matrix: " + std::string(ex.what()));
		lgr->write_warning_message("Returned empty Matrix");
		return DenseMatrix(4);
	}
}

auto
MeshElements::Rectangle::generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	try {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		double r0 = p0->r; double z0 = p0->z; double r1 = p3->r; double z1 = p3->z;
		double hr = r1 - r0; double hz = z1 - z0; double d = r0 / hr;
		generate_local_matrices(r0, hr, hz, d);
		DenseMatrix M(4);
		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				M(i, j) = _mrr[i % 2][j % 2] * _mz[i / 2][j / 2];
		//M(i, j) = (1.0 / _mu) * (_mrr[i % 2][j % 2] * _mz[i / 2][j / 2]);
		return M;
	}
	catch (const std::runtime_error& rt_ex) {
		lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
		lgr->write_warning_message("Returned empty Matrix");
		return DenseMatrix(4);
	}
}

auto 
MeshElements::Rectangle::generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	try {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		double r0 = p0->r; double z0 = p0->z; double r1 = p3->r; double z1 = p3->z;
		double hr = r1 - r0; double hz = z1 - z0; double d = r0 / hr;
		generate_local_matrices(r0, hr, hz, d);
		DenseMatrix M(4);
		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				M(i, j) = _mr[i % 2][j % 2] * _mz[i / 2][j / 2];
		//M(i, j) = _sigma * (_mr[i % 2][j % 2] * _mz[i / 2][j / 2]);
		return M;
	}
	catch (const std::runtime_error& rt_ex) {
		lgr->write_alert_message("Failure at Rectangle::generate_mass_matrix: " + std::string(rt_ex.what()));
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in Rectangle::generate_mass_matrix: " + std::string(ex.what()));
		lgr->write_warning_message("Returned empty Matrix");
		return DenseMatrix(4);
	}
}

auto
MeshElements::Rectangle::generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
						 , double  t
						 , std::variant<function2D, function3D> f) -> Vector {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	try {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		double r0 = p0->r; double z0 = p0->z; double r1 = p3->r; double z1 = p3->z;
		double hr = r1 - r0; double hz = z1 - z0; double d = r0 / hr;
		generate_local_matrices(r0, hr, hz, d);

		std::vector<double> f_vals = {
			std::get<function2D>(f)(r0, z0, t),
			std::get<function2D>(f)(r1, z0, t),
			std::get<function2D>(f)(r0, z1, t),
			std::get<function2D>(f)(r1, z1, t)
		};

		Vector V(4);
		V(0) = _mr[0][0] * _mz[0][0] * f_vals[0] + _mr[0][1] * _mz[0][0] * f_vals[1] + _mr[0][0] * _mz[0][1] * f_vals[2] + _mr[0][1] * _mz[0][1] * f_vals[3];
		V(1) = _mr[1][0] * _mz[0][0] * f_vals[0] + _mr[1][1] * _mz[0][0] * f_vals[1] + _mr[1][0] * _mz[0][1] * f_vals[2] + _mr[1][1] * _mz[0][1] * f_vals[3];
		V(2) = _mr[0][0] * _mz[1][0] * f_vals[0] + _mr[0][1] * _mz[1][0] * f_vals[1] + _mr[0][0] * _mz[1][1] * f_vals[2] + _mr[0][1] * _mz[1][1] * f_vals[3];
		V(3) = _mr[1][0] * _mz[1][0] * f_vals[0] + _mr[1][1] * _mz[1][0] * f_vals[1] + _mr[1][0] * _mz[1][1] * f_vals[2] + _mr[1][1] * _mz[1][1] * f_vals[3];
		return V;
	}
	catch (const std::runtime_error& rt_ex) {
		lgr->write_alert_message("Failure at Rectangle::generate_vector: " + std::string(rt_ex.what()));
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in Rectangle::generate_vector: " + std::string(ex.what()));
		lgr->write_warning_message("Returned empty Vector");
		return Vector(4);
	}
}

auto 
MeshElements::Rectangle::count_scalar(const std::vector<double>& q
									, const std::vector<std::shared_ptr<IPoint>>& points
									, std::shared_ptr<IPoint> point) -> double {
	
	decltype(auto) p = std::dynamic_pointer_cast<PointRZ>(point);
	decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
	decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);

	decltype(auto) tau_r = (p->r - p0->r) / (p3->r - p0->r);
	decltype(auto) tau_z = (p->z - p0->z) / (p3->z - p0->z);


	return q[0] * w_(tau_r) * w_(tau_z) + q[1] * w(tau_r) * w_(tau_z) +
		   q[2] * w_(tau_r) * w(tau_z) + q[3] * w(tau_r) * w(tau_z);
}
