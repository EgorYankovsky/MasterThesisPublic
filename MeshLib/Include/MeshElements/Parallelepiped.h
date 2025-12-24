#pragma once
#include "pch.h"
#include "../IMeshElement.h"

/*
class LocalMatrixG3D final : public ILocalMatrix {
private:
	double_t _lambda;
	const size_t _ksize = 12;

	double_t _hx;
	double_t _hy;
	double_t _hz;

	std::array<std::array<double_t, 4>, 4> G1 = { {{ 2.0,  1.0, -2.0, -1.0},
												   { 1.0,  2.0, -1.0, -2.0},
												   {-2.0, -1.0,  2.0,  1.0},
												   {-1.0, -2.0,  1.0,  2.0}} };

	std::array<std::array<double_t, 4>, 4> G2 = { {{ 2.0, -2.0,  1.0, -1.0},
												   {-2.0,  2.0, -1.0,  1.0},
												   { 1.0, -1.0,  2.0, -2.0},
												   {-1.0,  1.0, -2.0,  2.0}} };

	std::array<std::array<double_t, 4>, 4> G3 = { {{-2.0,  2.0, -1.0,  1.0},
												   {-1.0,  1.0, -2.0,  2.0},
												   { 2.0, -2.0,  1.0, -1.0},
												   { 1.0, -1.0,  2.0, -2.0}} };
public:
	LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t klambda);
	LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t klambda);
	~LocalMatrixG3D() {}
	double_t operator() (size_t i, size_t j) const override;
	inline size_t get_size() const override { return _ksize; };
};

LocalMatrixG3D::LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t klambda) {
	_hx = ribs[local_element.area[0]].p2->x - ribs[local_element.area[0]].p1->x;
	_hy = ribs[local_element.area[1]].p2->y - ribs[local_element.area[1]].p1->y;
	_hz = ribs[local_element.area[4]].p2->z - ribs[local_element.area[4]].p1->z;
	_lambda = klambda;
}

LocalMatrixG3D::LocalMatrixG3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t klambda) {
	_hx = points[ribs[local_element.area[0]].p2_index].x - points[ribs[local_element.area[0]].p1_index].x;
	_hy = points[ribs[local_element.area[1]].p2_index].y - points[ribs[local_element.area[1]].p1_index].y;
	_hz = points[ribs[local_element.area[4]].p2_index].z - points[ribs[local_element.area[4]].p1_index].z;
	_lambda = klambda;
}

double_t LocalMatrixG3D::operator()(size_t i, size_t j) const {
	if (i / 4 == 0 and j / 4 == 0) return _lambda * (_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hx * _hz) / (6.0 * _hy) * G2[i % 4][j % 4];
	if (i / 4 == 1 and j / 4 == 1) return _lambda * (_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4];
	if (i / 4 == 2 and j / 4 == 2) return _lambda * (_hx * _hz) / (6.0 * _hy) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4];
	if ((i / 4 == 1 and j / 4 == 0) or (i / 4 == 0 and j / 4 == 1)) return _lambda * -1.0 * _hz / 6.0 * G2[i % 4][j % 4];
	if ((i / 4 == 2 and j / 4 == 1) or (i / 4 == 1 and j / 4 == 2)) return _lambda * -1.0 * _hx / 6.0 * G1[i % 4][j % 4];
	if (i / 4 == 0 and j / 4 == 2) return _lambda * _hy / 6.0 * G3[i % 4][j % 4];
	if (i / 4 == 2 and j / 4 == 0) return _lambda * _hy / 6.0 * G3[j % 4][i % 4];
}
*/

/*
class LocalMatrixM3D final : public ILocalMatrix {
private:
	double_t _gamma;
	const size_t _ksize = 12;

	double_t _hx;
	double_t _hy;
	double_t _hz;

	std::array<std::array<double_t, 4>, 4> D = { {{4.0, 2.0, 2.0, 1.0},
												  {2.0, 4.0, 1.0, 2.0},
												  {2.0, 1.0, 4.0, 2.0},
												  {1.0, 2.0, 2.0, 4.0}} };
public:
	LocalMatrixM3D(double_t g, double_t hx, double_t hy, double_t hz) : _gamma(g), _hx(hx), _hy(hy), _hz(hz) {}
	LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t kgamma);
	LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t kgamma);
	~LocalMatrixM3D() {}
	double_t operator() (size_t i, size_t j) const override;
	inline size_t get_size() const override { return _ksize; };
};

LocalMatrixM3D::LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const double_t kgamma) {
	_hx = ribs[local_element.area[0]].p2->x - ribs[local_element.area[0]].p1->x;
	_hy = ribs[local_element.area[1]].p2->y - ribs[local_element.area[1]].p1->y;
	_hz = ribs[local_element.area[4]].p2->z - ribs[local_element.area[4]].p1->z;
	_gamma = kgamma;
}

LocalMatrixM3D::LocalMatrixM3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, const std::vector<Point3D>& points, const double_t kgamma) {
	_hx = points[ribs[local_element.area[0]].p2_index].x - points[ribs[local_element.area[0]].p1_index].x;
	_hy = points[ribs[local_element.area[1]].p2_index].y - points[ribs[local_element.area[1]].p1_index].y;
	_hz = points[ribs[local_element.area[4]].p2_index].z - points[ribs[local_element.area[4]].p1_index].z;
	_gamma = kgamma;
}

double_t LocalMatrixM3D::operator()(size_t i, size_t j) const {
	if (i / 4 == j / 4) return _gamma * _hx * _hy * _hz / 36.0 * D[i % 4][j % 4];
	return 0.0;
}*/

//class LocalVector3D final : public ILocalVector {
//private:
//	const size_t _ksize = 12;
//	double_t _x0; double_t _x1;
//	double_t _y0; double_t _y1;
//	double_t _z0; double_t _z1;
//	double_t _xm; double_t _ym; double_t _zm;
//	double_t _t;
//	//LocalMatrixM3D* M = nullptr_t();
//	std::array<double_t, 12> v;
//	inline double_t scalar_mult(vector3D p1, vector3D p2) { return p1[0] * p2[0] + p1[1] * p2[1] + p1[2] * p2[2]; };
//public:
//	LocalVector3D() { /*M = new LocalMatrixM3D(1.0, 1.0, 1.0, 1.0);*/ }
//	LocalVector3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, double_t time);
//	LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D>& points, const std::vector<Rib>& ribs, double_t time);
//	LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D>& points, const std::vector<Rib>& ribs, size_t index_t);
//	~LocalVector3D() {};
//	inline double_t operator() (size_t i) const override { return v[i]; };
//	inline double_t& operator() (size_t i) { return v[i]; };
//	inline size_t get_size() const { return _ksize; }
//};
//
//
//LocalVector3D::LocalVector3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, double_t time) {
//	_x0 = ribs[local_element.area[0]].p1->x;
//	_x1 = ribs[local_element.area[0]].p2->x;
//	_y0 = ribs[local_element.area[1]].p1->y;
//	_y1 = ribs[local_element.area[1]].p2->y;
//	_z0 = ribs[local_element.area[4]].p1->z;
//	_z1 = ribs[local_element.area[4]].p2->z;
//	_t = time;
//	_xm = 0.5 * (_x1 + _x0);
//	_ym = 0.5 * (_y1 + _y0);
//	_zm = 0.5 * (_z1 + _z0);
//	//M = new LocalMatrixM3D(local_element, ribs, 1.0);
//
//	std::array<double_t, 12> mults = {
//		DirectTask::static_get_E(_xm, _y0, _z0, _t)[0],
//		DirectTask::static_get_E(_xm, _y1, _z0, _t)[0],
//		DirectTask::static_get_E(_xm, _y0, _z1, _t)[0],
//		DirectTask::static_get_E(_xm, _y1, _z1, _t)[0],
//
//		DirectTask::static_get_E(_x0, _ym, _z0, _t)[1],
//		DirectTask::static_get_E(_x1, _ym, _z0, _t)[1],
//		DirectTask::static_get_E(_x0, _ym, _z1, _t)[1],
//		DirectTask::static_get_E(_x1, _ym, _z1, _t)[1],
//
//		0.0, 0.0, 0.0, 0.0
//	};
//
//	v = {
//		4.0 * mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + mults[3],
//		2.0 * mults[0] + 4.0 * mults[1] + mults[2] + 2.0 * mults[3],
//		2.0 * mults[0] + mults[1] + 4.0 * mults[2] + 2.0 * mults[3],
//		mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + 4.0 * mults[3],
//
//		4.0 * mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + mults[7],
//		2.0 * mults[4] + 4.0 * mults[5] + mults[6] + 2.0 * mults[7],
//		2.0 * mults[4] + mults[5] + 4.0 * mults[6] + 2.0 * mults[7],
//		mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + 4.0 * mults[7],
//
//		0.0, 0.0, 0.0, 0.0
//	};
//}
//
//LocalVector3D::LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D>& points,
//	const std::vector<Rib>& ribs, double_t time) {
//	const auto& r1 = ribs[local_element.area[0]];
//	const auto& r2 = ribs[local_element.area[1]];
//	const auto& r3 = ribs[local_element.area[4]];
//
//	_x0 = points[r1.p1_index].x;
//	_x1 = points[r1.p2_index].x;
//	_y0 = points[r2.p1_index].y;
//	_y1 = points[r2.p2_index].y;
//	_z0 = points[r3.p1_index].z;
//	_z1 = points[r3.p2_index].z;
//	_t = time;
//	_xm = 0.5 * (_x1 + _x0);
//	_ym = 0.5 * (_y1 + _y0);
//	_zm = 0.5 * (_z1 + _z0);
//
//	// not value, but vector q
//	std::array<double_t, 12> mults = { 0.0 }; // ?????????????? ??????
//
//#pragma omp parallel sections num_threads(8)
//	{
//#pragma omp section
//		mults[0] = DirectTask::static_get_E(_xm, _y0, _z0, _t)[0];
//
//#pragma omp section
//		mults[1] = DirectTask::static_get_E(_xm, _y1, _z0, _t)[0];
//
//#pragma omp section
//		mults[2] = DirectTask::static_get_E(_xm, _y0, _z1, _t)[0];
//
//#pragma omp section
//		mults[3] = DirectTask::static_get_E(_xm, _y1, _z1, _t)[0];
//
//#pragma omp section
//		mults[4] = DirectTask::static_get_E(_x0, _ym, _z0, _t)[1];
//
//#pragma omp section
//		mults[5] = DirectTask::static_get_E(_x1, _ym, _z0, _t)[1];
//
//#pragma omp section
//		mults[6] = DirectTask::static_get_E(_x0, _ym, _z1, _t)[1];
//
//#pragma omp section
//		mults[7] = DirectTask::static_get_E(_x1, _ym, _z1, _t)[1];
//
//		// ????????? ???????? (8-11) ??? ???????????????? ??????
//	}
//
//	v = {
//		4.0 * mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + mults[3],
//		2.0 * mults[0] + 4.0 * mults[1] + mults[2] + 2.0 * mults[3],
//		2.0 * mults[0] + mults[1] + 4.0 * mults[2] + 2.0 * mults[3],
//		mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + 4.0 * mults[3],
//
//		4.0 * mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + mults[7],
//		2.0 * mults[4] + 4.0 * mults[5] + mults[6] + 2.0 * mults[7],
//		2.0 * mults[4] + mults[5] + 4.0 * mults[6] + 2.0 * mults[7],
//		mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + 4.0 * mults[7],
//
//		0.0, 0.0, 0.0, 0.0
//	};
//}
//
//LocalVector3D::LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D>& points, const std::vector<Rib>& ribs, size_t index_t) {
//	const auto& r1 = ribs[local_element.area[0]];
//	const auto& r2 = ribs[local_element.area[1]];
//	const auto& r3 = ribs[local_element.area[4]];
//
//	_x0 = points[r1.p1_index].x;
//	_x1 = points[r1.p2_index].x;
//	_y0 = points[r2.p1_index].y;
//	_y1 = points[r2.p2_index].y;
//	_z0 = points[r3.p1_index].z;
//	_z1 = points[r3.p2_index].z;
//	_t = 0.0; // !!!
//	_xm = 0.5 * (_x1 + _x0);
//	_ym = 0.5 * (_y1 + _y0);
//	_zm = 0.5 * (_z1 + _z0);
//
//	// not value, but vector q
//
//	std::array<double_t, 12> mults = {
//		DirectTask::static_get_E(_xm, _y0, _z0, _t)[0],
//		DirectTask::static_get_E(_xm, _y1, _z0, _t)[0],
//		DirectTask::static_get_E(_xm, _y0, _z1, _t)[0],
//		DirectTask::static_get_E(_xm, _y1, _z1, _t)[0],
//
//		DirectTask::static_get_E(_x0, _ym, _z0, _t)[1],
//		DirectTask::static_get_E(_x1, _ym, _z0, _t)[1],
//		DirectTask::static_get_E(_x0, _ym, _z1, _t)[1],
//		DirectTask::static_get_E(_x1, _ym, _z1, _t)[1],
//
//		0.0, 0.0, 0.0, 0.0
//	};
//
//	v = {
//		4.0 * mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + mults[3],
//		2.0 * mults[0] + 4.0 * mults[1] + mults[2] + 2.0 * mults[3],
//		2.0 * mults[0] + mults[1] + 4.0 * mults[2] + 2.0 * mults[3],
//		mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + 4.0 * mults[3],
//
//		4.0 * mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + mults[7],
//		2.0 * mults[4] + 4.0 * mults[5] + mults[6] + 2.0 * mults[7],
//		2.0 * mults[4] + mults[5] + 4.0 * mults[6] + 2.0 * mults[7],
//		mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + 4.0 * mults[7],
//
//		0.0, 0.0, 0.0, 0.0
//	};
//}


class Parallelepiped final : public IMeshElement {
private:

	double_t _x0;
	double_t _x1;
	
	double_t _y0;
	double_t _y1;
	
	double_t _z0;
	double_t _z1;

	double_t _hx;
	double_t _hy;
	double_t _hz;

	double_t _mu;
	double_t _sigma;
	double_t _gamma; 

	std::array<std::array<double_t, 4>, 4> G1 = { {{ 2.0,  1.0, -2.0, -1.0},
												   { 1.0,  2.0, -1.0, -2.0},
												   {-2.0, -1.0,  2.0,  1.0},
												   {-1.0, -2.0,  1.0,  2.0}} };

	std::array<std::array<double_t, 4>, 4> G2 = { {{ 2.0, -2.0,  1.0, -1.0},
												   {-2.0,  2.0, -1.0,  1.0},
												   { 1.0, -1.0,  2.0, -2.0},
												   {-1.0,  1.0, -2.0,  2.0}} };

	std::array<std::array<double_t, 4>, 4> G3 = { {{-2.0,  2.0, -1.0,  1.0},
												   {-1.0,  1.0, -2.0,  2.0},
												   { 2.0, -2.0,  1.0, -1.0},
												   { 1.0, -1.0,  2.0, -2.0}} };
	
	std::array<std::array<double_t, 4>, 4> D = { {{4.0, 2.0, 2.0, 1.0},
												  {2.0, 4.0, 1.0, 2.0},
												  {2.0, 1.0, 4.0, 2.0},
												  {1.0, 2.0, 2.0, 4.0}} };



public:
	// Just for testing
	inline auto mu() const noexcept -> double_t { return _mu; }
	inline auto sigma() const noexcept -> double_t { return _sigma; }
	inline auto gamma() const noexcept -> double_t { return _gamma; }

	Parallelepiped() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
	Parallelepiped(double_t mu, double_t sigma, double_t gamma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) {
	};
	
	Parallelepiped(const std::vector<std::shared_ptr<IPoint>>& points, 
				   double_t mu, double_t sigma, double_t gamma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
		decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);
		_x0 = p0->x; _y0 = p0->y; _z0 = p0->z;
		_x1 = p7->x; _y1 = p7->y; _z1 = p7->z;
		_hx = _x1 - _x0; _hy = _y1 - _y0; _hz = _z1 - _z0;
	};

	~Parallelepiped() {};
	
	auto 
	generate_stiffness_matrix() -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		decltype(auto) clgr = std::make_unique<ConsoleLogger>(); clgr->write_warning_message("No matter what is going on, but check mu statement");
		clgr->write_warning_message("No matter what is going on, but check element_index statement");
		try {
			DenseMatrix M(12);
			for (size_t i(0); i < 12; ++i)
				for (size_t j(0); j < 12; ++j) {
					if (i / 4 == 0 && j / 4 == 0) {
						M(i, j) = (1.0 / _mu) * ((_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hx * _hz) / (6.0 * _hy) * G2[i % 4][j % 4]);
						continue;
					}
					else if (i / 4 == 1 && j / 4 == 1) {
						M(i, j) = (1.0 / _mu) * ((_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4]);
						continue;
					}
					else if (i / 4 == 2 && j / 4 == 2) {
						M(i, j) = (1.0 / _mu) * ((_hx * _hz) / (6.0 * _hy) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4]);
						continue;
					}
					else if ((i / 4 == 1 && j / 4 == 0) || (i / 4 == 0 && j / 4 == 1)) {
						M(i, j) = (1.0 / _mu) * -1.0 * _hz / 6.0 * G2[i % 4][j % 4];
						continue;
					}
					else if ((i / 4 == 2 && j / 4 == 1) || (i / 4 == 1 && j / 4 == 2)) {
						M(i, j) = (1.0 / _mu) * -1.0 * _hx / 6.0 * G1[i % 4][j % 4];
						continue;
					}
					else if (i / 4 == 0 && j / 4 == 2) {
						M(i, j) = (1.0 / _mu) * _hy / 6.0 * G3[i % 4][j % 4];
						continue;
					}
					else if (i / 4 == 2 && j / 4 == 0) {
						M(i, j) = (1.0 / _mu) * _hy / 6.0 * G3[j % 4][i % 4];
						continue;
					}
					else lgr->write_alert_message("Out of range.");
			}
			return M;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Matrix");
			return DenseMatrix(12);
		}
	}

	auto 
	generate_mass_matrix() -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		decltype(auto) clgr = std::make_unique<ConsoleLogger>(); clgr->write_warning_message("No matter what is going on, but check c statement");
		clgr->write_warning_message("No matter what is going on, but check element_index statement");
		try {
			DenseMatrix M(12);
			for (size_t i(0); i < 12; ++i)
				for (size_t j(0); j < 12; ++j) {
					if (i / 4 == j / 4) M(i, j) = _sigma * _hx * _hy * _hz / 36.0 * D[i % 4][j % 4];
					else M(i,j) = 0.0;
				}
			return M;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Matrix");
			return DenseMatrix(12);
		}
	}
	
	auto generate_potential_matrix() -> DenseMatrix override {
		throw std::exception("Parallelepiped::generate_potential_matrix not implemented.");
	}
	
	auto generate_vector(double_t  t, std::variant<function2D, function3D> f) -> Vector override {
	
		decltype(auto) lgr = std::make_unique<FileLogger>();
		decltype(auto) clgr = std::make_unique<ConsoleLogger>(); clgr->write_warning_message("No matter what is going on, but check mu statement");
		clgr->write_warning_message("No matter what is going on, but check element_index statement");

		auto scal_mult = [](vector3D a, vector3D b) -> double_t { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
		auto divide = [](vector3D v, double_t c) -> vector3D { return { v[0] / c, v[1] / c, v[2] / 2 }; };
		auto len = [](vector3D v) -> double_t { return sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); };

		try {
			double_t xm = 0.5 * (_x0 + _x1); double_t ym = 0.5 * (_y0 + _y1); double_t zm = 0.5 * (_z0 + _z1);
			std::array<double_t, 12> vect = {
				scal_mult(std::get<function3D>(f)(xm, _y0, _z0, t), vector3D{1.0, 0.0, 0.0}),
				scal_mult(std::get<function3D>(f)(xm, _y1, _z0, t), vector3D{1.0, 0.0, 0.0}),
				scal_mult(std::get<function3D>(f)(xm, _y0, _z1, t), vector3D{1.0, 0.0, 0.0}),
				scal_mult(std::get<function3D>(f)(xm, _y1, _z1, t), vector3D{1.0, 0.0, 0.0}),
			
				scal_mult(std::get<function3D>(f)(_x0, ym, _z0, t), vector3D{0.0, 1.0, 0.0}),
				scal_mult(std::get<function3D>(f)(_x1, ym, _z0, t), vector3D{0.0, 1.0, 0.0}),
				scal_mult(std::get<function3D>(f)(_x0, ym, _z1, t), vector3D{0.0, 1.0, 0.0}),
				scal_mult(std::get<function3D>(f)(_x1, ym, _z1, t), vector3D{0.0, 1.0, 0.0}),
			
				scal_mult(std::get<function3D>(f)(_x0, _y0, zm, t), vector3D{0.0, 0.0, 1.0}),
				scal_mult(std::get<function3D>(f)(_x1, _y0, zm, t), vector3D{0.0, 0.0, 1.0}),
				scal_mult(std::get<function3D>(f)(_x0, _y1, zm, t), vector3D{0.0, 0.0, 1.0}),
				scal_mult(std::get<function3D>(f)(_x1, _y1, zm, t), vector3D{0.0, 0.0, 1.0}),
			};
			decltype(auto) M = (1.0 / _sigma) * generate_mass_matrix();
			Vector b(12);
			for (size_t i(0); i < 12; ++i) {
				double_t sum0(0.0);
				for (size_t j(0); j < 12; ++j) sum0 += M(i, j) * vect[j];
				b(i) = sum0;
			}
			return b;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Matrix");
			return Vector(12);
		}
	}
};