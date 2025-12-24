#pragma once
#include "pch.h"
#include "../IMeshElement.h"

class Parallelepiped final : public IMeshElement {
private:

	double_t _x0; double_t _x1; double_t _hx;
	double_t _y0; double_t _y1; double_t _hy;
	double_t _z0; double_t _z1; double_t _hz;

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
	
	Parallelepiped(const std::vector<std::shared_ptr<IPoint>>& points) :
		_mu(0.0), _sigma(0.0), _gamma(0.0) {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
		decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);
		_x0 = p0->x; _y0 = p0->y; _z0 = p0->z;
		_x1 = p7->x; _y1 = p7->y; _z1 = p7->z;
		_hx = _x1 - _x0; _hy = _y1 - _y0; _hz = _z1 - _z0;
	};
	
	~Parallelepiped() {};
	
	auto 
	generate_stiffness_matrix() const -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(12);
			for (size_t i(0); i < 12; ++i)
				for (size_t j(0); j < 12; ++j) {
					if (i / 4 == 0 && j / 4 == 0) {
						M(i, j) = (_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hx * _hz) / (6.0 * _hy) * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * ((_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hx * _hz) / (6.0 * _hy) * G2[i % 4][j % 4]);
						continue;
					}
					else if (i / 4 == 1 && j / 4 == 1) {
						M(i, j) = (_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * ((_hx * _hy) / (6.0 * _hz) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4]);
						continue;
					}
					else if (i / 4 == 2 && j / 4 == 2) {
						M(i, j) = (_hx * _hz) / (6.0 * _hy) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * ((_hx * _hz) / (6.0 * _hy) * G1[i % 4][j % 4] + (_hy * _hz) / (6.0 * _hx) * G2[i % 4][j % 4]);
						continue;
					}
					else if ((i / 4 == 1 && j / 4 == 0) || (i / 4 == 0 && j / 4 == 1)) {
						M(i, j) = -1.0 * _hz / 6.0 * G2[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * -1.0 * _hz / 6.0 * G2[i % 4][j % 4];
						continue;
					}
					else if ((i / 4 == 2 && j / 4 == 1) || (i / 4 == 1 && j / 4 == 2)) {
						M(i, j) = -1.0 * _hx / 6.0 * G1[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * -1.0 * _hx / 6.0 * G1[i % 4][j % 4];
						continue;
					}
					else if (i / 4 == 0 && j / 4 == 2) {
						M(i, j) = _hy / 6.0 * G3[i % 4][j % 4];
						//M(i, j) = (1.0 / _mu) * _hy / 6.0 * G3[i % 4][j % 4];
						continue;
					}
					else if (i / 4 == 2 && j / 4 == 0) {
						M(i, j) = _hy / 6.0 * G3[j % 4][i % 4];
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
	generate_mass_matrix() const -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(12);
			for (size_t i(0); i < 12; ++i)
				for (size_t j(0); j < 12; ++j) {
					if (i / 4 == j / 4) M(i, j) = _hx * _hy * _hz / 36.0 * D[i % 4][j % 4];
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
	generate_potential_matrix() const -> DenseMatrix override {
		throw std::exception("Parallelepiped::generate_potential_matrix not implemented.");
	}
	
	auto 
	generate_vector(double_t  t, std::variant<function2D, function3D> f) const -> Vector override {
	
		decltype(auto) lgr = std::make_unique<FileLogger>();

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
			decltype(auto) M = generate_mass_matrix();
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