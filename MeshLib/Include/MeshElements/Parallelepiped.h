#pragma once
#include "pch.h"
#include "../IMeshElement.h"

class Parallelepiped final : public IMeshElement {
private:

	//double_t _x0; double_t _x1; double_t _hx;
	//double_t _y0; double_t _y1; double_t _hy;
	//double_t _z0; double_t _z1; double_t _hz;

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
	Parallelepiped(double_t mu, double_t gamma, double_t sigma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) {};
	
	~Parallelepiped() {};
	
	auto 
	generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {

			decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
			decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);
			double_t x0 = p0->x; double_t y0 = p0->y; double_t z0 = p0->z;
			double_t x1 = p7->x; double_t y1 = p7->y; double_t z1 = p7->z;
			double_t hx = x1 - x0; double_t hy = y1 - y0; double_t hz = z1 - z0;

			DenseMatrix M(12);
			for (size_t i(0); i < 12; ++i)
				for (size_t j(0); j < 12; ++j) {
					if (i / 4 == 0 && j / 4 == 0) {
						M(i, j) = (hx * hy) / (6.0 * hz) * G1[i % 4][j % 4] + (hx * hz) / (6.0 * hy) * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * ((_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hx * _hz) / (6.0 * _hy) * G2[i % 4][j % 4]);
						continue;
					}
					else if (i / 4 == 1 && j / 4 == 1) {
						M(i, j) = (hx * hy) / (6.0 * hz) * G1[i % 4][j % 4] + (hy * hz) / (6.0 * hx) * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * ((_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4]);
						continue;
					}
					else if (i / 4 == 2 && j / 4 == 2) {
						M(i, j) = (hx * hz) / (6.0 * hy) * G1[i % 4][j % 4] + (hy * hz) / (6.0 * hx) * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * ((_hx * _hz) / (6.0 * _hy) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4]);
						continue;
					}
					else if ((i / 4 == 1 && j / 4 == 0) || (i / 4 == 0 && j / 4 == 1)) {
						M(i, j) = -1.0 * hz / 6.0 * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * -1.0 * _hz / 6.0 * G2[i % 4][j % 4];
						continue;
					}
					else if ((i / 4 == 2 && j / 4 == 1) || (i / 4 == 1 && j / 4 == 2)) {
						M(i, j) = -1.0 * hx / 6.0 * G1[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * -1.0 * _hx / 6.0 * G1[i % 4][j % 4];
						continue;
					}
					else if (i / 4 == 0 && j / 4 == 2) {
						M(i, j) = hy / 6.0 * G3[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * _hy / 6.0 * G3[i % 4][j % 4];
						continue;
					}
					else if (i / 4 == 2 && j / 4 == 0) {
						M(i, j) = hy / 6.0 * G3[j % 4][i % 4];
						//M(i, j) = (1.0 / _mu) * _hy / 6.0 * G3[j % 4][i % 4];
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
	generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
			decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);
			double_t x0 = p0->x; double_t y0 = p0->y; double_t z0 = p0->z;
			double_t x1 = p7->x; double_t y1 = p7->y; double_t z1 = p7->z;
			double_t hx = x1 - x0; double_t hy = y1 - y0; double_t hz = z1 - z0;
			DenseMatrix M(12);
			for (size_t i(0); i < 12; ++i)
				for (size_t j(0); j < 12; ++j) {
					if (i / 4 == j / 4) M(i, j) = hx * hy * hz / 36.0 * D[i % 4][j % 4];
					//if (i / 4 == j / 4) M(i, j) = _sigma * _hx * _hy * _hz / 36.0 * D[i % 4][j % 4];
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
	
	auto 
	generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix override {
		throw std::exception("Parallelepiped::generate_potential_matrix not implemented.");
	}
	
	auto 
	generate_vector(const std::vector<std::shared_ptr<IPoint>>& points, double_t  t, std::variant<function2D, function3D> f) -> Vector override {
	
		decltype(auto) lgr = std::make_unique<FileLogger>();

		auto scal_mult = [](vector3D a, vector3D b) -> double_t { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
		auto divide = [](vector3D v, double_t c) -> vector3D { return { v[0] / c, v[1] / c, v[2] / 2 }; };
		auto len = [](vector3D v) -> double_t { return sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); };

		try {
			decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
			decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);
			double_t x0 = p0->x; double_t y0 = p0->y; double_t z0 = p0->z;
			double_t x1 = p7->x; double_t y1 = p7->y; double_t z1 = p7->z;
			double_t hx = x1 - x0; double_t hy = y1 - y0; double_t hz = z1 - z0;


			double_t xm = 0.5 * (x0 + x1); double_t ym = 0.5 * (y0 + y1); double_t zm = 0.5 * (z0 + z1);
			std::array<double_t, 12> vect = {
				scal_mult(std::get<function3D>(f)(xm, y1, z0, t), vector3D{1.0, 0.0, 0.0}),
				scal_mult(std::get<function3D>(f)(xm, y0, z0, t), vector3D{1.0, 0.0, 0.0}),
				scal_mult(std::get<function3D>(f)(xm, y0, z1, t), vector3D{1.0, 0.0, 0.0}),
				scal_mult(std::get<function3D>(f)(xm, y1, z1, t), vector3D{1.0, 0.0, 0.0}),
			
				scal_mult(std::get<function3D>(f)(x0, ym, z0, t), vector3D{0.0, 1.0, 0.0}),
				scal_mult(std::get<function3D>(f)(x1, ym, z0, t), vector3D{0.0, 1.0, 0.0}),
				scal_mult(std::get<function3D>(f)(x0, ym, z1, t), vector3D{0.0, 1.0, 0.0}),
				scal_mult(std::get<function3D>(f)(x1, ym, z1, t), vector3D{0.0, 1.0, 0.0}),
			
				scal_mult(std::get<function3D>(f)(x0, y0, zm, t), vector3D{0.0, 0.0, 1.0}),
				scal_mult(std::get<function3D>(f)(x1, y0, zm, t), vector3D{0.0, 0.0, 1.0}),
				scal_mult(std::get<function3D>(f)(x0, y1, zm, t), vector3D{0.0, 0.0, 1.0}),
				scal_mult(std::get<function3D>(f)(x1, y1, zm, t), vector3D{0.0, 0.0, 1.0}),
			};
			decltype(auto) M = generate_mass_matrix(points);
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